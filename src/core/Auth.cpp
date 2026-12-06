#include "core/Auth.h"

#include <cctype>
#include <fstream>
#include <sstream>
#include <utility>

#include "core/Util.h"

namespace {

    bool isJsonPath(const std::string& path) {
        return path.size() >= 5 && path.compare(path.size() - 5, 5, ".json") == 0;
    }

    std::string escapeJson(const std::string& s) {
        std::string out;
        out.reserve(s.size());
        for (char c : s) {
            if (c == '"') out += "\\\"";
            else if (c == '\\') out += "\\\\";
            else if (c == '\n') out += "\\n";
            else if (c == '\r') out += "\\r";
            else if (c == '\t') out += "\\t";
            else out += c;
        }
        return out;
    }

    std::string extractJsonString(const std::string& obj, const std::string& key) {
        std::string pat = "\"" + key + "\"";
        size_t pos = obj.find(pat);
        if (pos == std::string::npos) return "";
        pos = obj.find(':', pos + pat.size());
        if (pos == std::string::npos) return "";
        pos = obj.find('"', pos + 1);
        if (pos == std::string::npos) return "";
        std::string val;
        for (size_t i = pos + 1; i < obj.size(); ++i) {
            if (obj[i] == '\\' && i + 1 < obj.size()) {
                char next = obj[++i];
                if (next == 'n') val += '\n';
                else if (next == 'r') val += '\r';
                else if (next == 't') val += '\t';
                else val += next;
            } else if (obj[i] == '"') {
                break;
            } else {
                val += obj[i];
            }
        }
        return val;
    }

}  // namespace

User::User(std::string username, std::string password, UserRole role, std::string employeeId)
    : username_(std::move(username)),
    password_(std::move(password)),
    role_(role),
    employeeId_(std::move(employeeId)) {}

    std::string User::toCSV() const {
        return username_ + "," + password_ + "," + Types::toString(role_) + "," + employeeId_;
    }

AuthManager::AuthManager(std::string filePath) : filePath_(std::move(filePath)) {}

void AuthManager::load() {
    current_ = nullptr;
    users_.clear();
    if (isJsonPath(filePath_)) {
        std::ifstream in(filePath_);
        if (!in.is_open()) return;
        std::ostringstream ss;
        ss << in.rdbuf();
        std::string content = ss.str();
        size_t pos = 0;
        while (true) {
            size_t objStart = content.find('{', pos);
            if (objStart == std::string::npos) break;
            size_t objEnd = content.find('}', objStart);
            if (objEnd == std::string::npos) break;
            std::string obj = content.substr(objStart, objEnd - objStart + 1);
            std::string username = extractJsonString(obj, "username");
            std::string password = extractJsonString(obj, "password");
            std::string roleStr = extractJsonString(obj, "role");
            std::string empId = extractJsonString(obj, "employeeId");
            if (!username.empty()) {
                users_.emplace_back(username, password, Types::parseUserRole(roleStr), empId);
            }
            pos = objEnd + 1;
        }
        return;
    }
    for (const auto& line : Util::readLines(filePath_)) {
        auto f = Util::split(line, ',');
        if (f.size() < 3) continue;
        users_.emplace_back(f[0], f[1], Types::parseUserRole(f[2]), f.size() > 3 ? f[3] : "");
    }
}

void AuthManager::save() const {
    if (isJsonPath(filePath_)) {
        std::vector<std::string> lines;
        lines.push_back("[");
        for (size_t i = 0; i < users_.size(); ++i) {
            const auto& u = users_[i];
            std::string comma = (i + 1 < users_.size()) ? "," : "";
            lines.push_back("  {");
            lines.push_back("    \"username\": \"" + escapeJson(u.getUsername()) + "\",");
            lines.push_back("    \"password\": \"" + escapeJson(u.getPassword()) + "\",");
            lines.push_back("    \"role\": \"" + escapeJson(Types::toString(u.getRole())) + "\",");
            lines.push_back("    \"employeeId\": \"" + escapeJson(u.getEmployeeId()) + "\"");
            lines.push_back("  }" + comma);
        }
        lines.push_back("]");
        Util::writeLines(filePath_, lines);
        return;
    }
    std::vector<std::string> lines;
    for (const auto& u : users_) lines.push_back(u.toCSV());
    Util::writeLines(filePath_, lines);
}

void AuthManager::seedDefaults() {
    users_.clear();
    users_.emplace_back("admin", "admin123", UserRole::Admin, "");
    users_.emplace_back("manager", "manager123", UserRole::Manager, "EMP-10003");
    users_.emplace_back("staff", "staff123", UserRole::Staff, "EMP-10001");
    save();
}

bool AuthManager::login(const std::string& username, const std::string& password) {
    for (const auto& u : users_) {
        if (u.getUsername() == username && u.checkPassword(password)) {
            current_ = &u;
            return true;
        }
    }
    current_ = nullptr;
    return false;
}

bool AuthManager::registerUser(const std::string& username, const std::string& password,
        UserRole role, const std::string& employeeId,
        std::string* error) {
    if (username.empty()) {
        if (error) *error = "Username cannot be empty.";
        return false;
    }
    for (char c : username) {
        if (std::isspace(static_cast<unsigned char>(c)) || c == ',') {
            if (error) *error = "Username cannot contain spaces or commas.";
            return false;
        }
    }
    if (password.size() < 4) {
        if (error) *error = "Password must be at least 4 characters.";
        return false;
    }
    for (const auto& u : users_) {
        if (u.getUsername() == username) {
            if (error) *error = "Username already exists.";
            return false;
        }
    }
    users_.emplace_back(username, password, role, employeeId);
    current_ = nullptr;  // vector may have reallocated
    save();
    return true;
}

bool AuthManager::canManage() const {
    return current_ && (current_->getRole() == UserRole::Admin || current_->getRole() == UserRole::Manager);
}

std::vector<std::string> AuthManager::describeUsers() const {
    std::vector<std::string> out;
    for (const auto& u : users_) out.push_back(u.toCSV());
    return out;
}
