/*****************************************************************
 * Program  : Employee Management System (EMS) - terminal UI
 * File     : Auth.cpp
 * Implemented by : Izza Athirah binti Imam Bux Brohi (108104)
 * AI usage : see AI_USAGE.md
 *****************************************************************/
#include "core/Auth.h"

#include <array>
#include <cctype>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <random>
#include <sstream>
#include <utility>

#include "core/Util.h"

namespace {

constexpr int kMaxFailedAttempts = 5;
constexpr int kLockoutSeconds = 30;
constexpr const char* kHashPrefix = "sha256$";

// Compact SHA-256 implementation (FIPS 180-4)
std::string sha256Hex(const std::string& input) {
    static constexpr std::array<uint32_t, 64> K = {
        0x428a2f98, 0x71374491, 0xb5c0fbcf, 0xe9b5dba5, 0x3956c25b, 0x59f111f1, 0x923f82a4, 0xab1c5ed5,
        0xd807aa98, 0x12835b01, 0x243185be, 0x550c7dc3, 0x72be5d74, 0x80deb1fe, 0x9bdc06a7, 0xc19bf174,
        0xe49b69c1, 0xefbe4786, 0x0fc19dc6, 0x240ca1cc, 0x2de92c6f, 0x4a7484aa, 0x5cb0a9dc, 0x76f988da,
        0x983e5152, 0xa831c66d, 0xb00327c8, 0xbf597fc7, 0xc6e00bf3, 0xd5a79147, 0x06ca6351, 0x14292967,
        0x27b70a85, 0x2e1b2138, 0x4d2c6dfc, 0x53380d13, 0x650a7354, 0x766a0abb, 0x81c2c92e, 0x92722c85,
        0xa2bfe8a1, 0xa81a664b, 0xc24b8b70, 0xc76c51a3, 0xd192e819, 0xd6990624, 0xf40e3585, 0x106aa070,
        0x19a4c116, 0x1e376c08, 0x2748774c, 0x34b0bcb5, 0x391c0cb3, 0x4ed8aa4a, 0x5b9cca4f, 0x682e6ff3,
        0x748f82ee, 0x78a5636f, 0x84c87814, 0x8cc70208, 0x90befffa, 0xa4506ceb, 0xbef9a3f7, 0xc67178f2
    };
    auto rotr = [](uint32_t x, uint32_t n) { return (x >> n) | (x << (32 - n)); };

    std::vector<uint8_t> msg(input.begin(), input.end());
    uint64_t bitLen = static_cast<uint64_t>(msg.size()) * 8ULL;
    msg.push_back(0x80);
    while ((msg.size() % 64) != 56) msg.push_back(0x00);
    for (int i = 7; i >= 0; --i) msg.push_back(static_cast<uint8_t>((bitLen >> (i * 8)) & 0xFF));

    uint32_t h[8] = {
        0x6a09e667, 0xbb67ae85, 0x3c6ef372, 0xa54ff53a,
        0x510e527f, 0x9b05688c, 0x1f83d9ab, 0x5be0cd19
    };

    for (size_t offset = 0; offset < msg.size(); offset += 64) {
        uint32_t w[64]{};
        for (int i = 0; i < 16; ++i) {
            w[i] = (static_cast<uint32_t>(msg[offset + i * 4]) << 24) |
                   (static_cast<uint32_t>(msg[offset + i * 4 + 1]) << 16) |
                   (static_cast<uint32_t>(msg[offset + i * 4 + 2]) << 8) |
                   static_cast<uint32_t>(msg[offset + i * 4 + 3]);
        }
        for (int i = 16; i < 64; ++i) {
            uint32_t s0 = rotr(w[i - 15], 7) ^ rotr(w[i - 15], 18) ^ (w[i - 15] >> 3);
            uint32_t s1 = rotr(w[i - 2], 17) ^ rotr(w[i - 2], 19) ^ (w[i - 2] >> 10);
            w[i] = w[i - 16] + s0 + w[i - 7] + s1;
        }
        uint32_t a = h[0], b = h[1], c = h[2], d = h[3];
        uint32_t e = h[4], f = h[5], g = h[6], hh = h[7];
        for (int i = 0; i < 64; ++i) {
            uint32_t S1 = rotr(e, 6) ^ rotr(e, 11) ^ rotr(e, 25);
            uint32_t ch = (e & f) ^ ((~e) & g);
            uint32_t temp1 = hh + S1 + ch + K[i] + w[i];
            uint32_t S0 = rotr(a, 2) ^ rotr(a, 13) ^ rotr(a, 22);
            uint32_t maj = (a & b) ^ (a & c) ^ (b & c);
            uint32_t temp2 = S0 + maj;
            hh = g; g = f; f = e; e = d + temp1;
            d = c; c = b; b = a; a = temp1 + temp2;
        }
        h[0] += a; h[1] += b; h[2] += c; h[3] += d;
        h[4] += e; h[5] += f; h[6] += g; h[7] += hh;
    }

    std::ostringstream os;
    os << std::hex << std::setfill('0');
    for (uint32_t v : h) os << std::setw(8) << v;
    return os.str();
}

std::string randomSaltHex() {
    std::random_device rd;
    std::mt19937_64 gen(rd());
    uint64_t val = gen();
    std::ostringstream os;
    os << std::hex << std::setfill('0') << std::setw(16) << val;
    return os.str();
}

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

size_t findMatchingBrace(const std::string& s, size_t openPos) {
    bool inString = false;
    int depth = 0;
    for (size_t i = openPos; i < s.size(); ++i) {
        char c = s[i];
        if (inString) {
            if (c == '\\' && i + 1 < s.size()) {
                ++i;
            } else if (c == '"') {
                inString = false;
            }
        } else {
            if (c == '"') inString = true;
            else if (c == '{') ++depth;
            else if (c == '}') {
                --depth;
                if (depth == 0) return i;
            }
        }
    }
    return std::string::npos;
}

}  // namespace

User::User(std::string username, std::string password, UserRole role, std::string employeeId)
    : username_(std::move(username)),
      password_(std::move(password)),
      role_(role),
      employeeId_(std::move(employeeId)) {}

bool User::isHashed() const {
    return password_.rfind(kHashPrefix, 0) == 0;
}

std::string User::hashPassword(const std::string& plain) {
    std::string salt = randomSaltHex();
    return std::string(kHashPrefix) + salt + "$" + sha256Hex(salt + ":" + plain);
}

bool User::checkPassword(const std::string& password) const {
    if (!isHashed()) return password_ == password;
    std::string rest = password_.substr(std::string(kHashPrefix).size());
    size_t sep = rest.find('$');
    if (sep == std::string::npos) return false;
    std::string salt = rest.substr(0, sep);
    std::string expected = rest.substr(sep + 1);
    return sha256Hex(salt + ":" + password) == expected;
}

std::string User::toCSV() const {
    return username_ + "," + password_ + "," + Types::toString(role_) + "," + employeeId_;
}

AuthManager::AuthManager(std::string filePath) : filePath_(std::move(filePath)) {}

void AuthManager::load() {
    currentUsername_.clear();
    attempts_.clear();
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
            size_t objEnd = findMatchingBrace(content, objStart);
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
    users_.emplace_back("admin", User::hashPassword("admin123"), UserRole::Admin, "");
    users_.emplace_back("manager", User::hashPassword("manager123"), UserRole::Manager, "EMP-10003");
    users_.emplace_back("staff", User::hashPassword("staff123"), UserRole::Staff, "EMP-10001");
    save();
}

bool AuthManager::isLockedOut(const std::string& username, int* remainingSeconds) const {
    auto it = attempts_.find(username);
    if (it == attempts_.end()) return false;
    auto now = std::chrono::steady_clock::now();
    if (it->second.lockedUntil > now) {
        if (remainingSeconds) {
            auto secs = std::chrono::duration_cast<std::chrono::seconds>(
                it->second.lockedUntil - now).count();
            *remainingSeconds = static_cast<int>(secs) + 1;
        }
        return true;
    }
    return false;
}

bool AuthManager::login(const std::string& username, const std::string& password) {
    if (isLockedOut(username)) {
        currentUsername_.clear();
        return false;
    }
    for (auto& u : users_) {
        if (u.getUsername() == username && u.checkPassword(password)) {
            attempts_.erase(username);
            if (!u.isHashed()) {
                u.setPassword(User::hashPassword(password));
                save();
            }
            currentUsername_ = u.getUsername();
            return true;
        }
    }
    auto& state = attempts_[username];
    state.failures += 1;
    if (state.failures >= kMaxFailedAttempts) {
        state.lockedUntil = std::chrono::steady_clock::now() + std::chrono::seconds(kLockoutSeconds);
        state.failures = 0;
    }
    currentUsername_.clear();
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
    if (password.size() < 8) {
        if (error) *error = "Password must be at least 8 characters.";
        return false;
    }
    bool hasAlpha = false;
    bool hasDigitOrSymbol = false;
    for (unsigned char c : password) {
        if (std::isalpha(c)) hasAlpha = true;
        else if (std::isdigit(c) || std::ispunct(c)) hasDigitOrSymbol = true;
    }
    if (!hasAlpha || !hasDigitOrSymbol) {
        if (error) *error = "Password must include letters and a number or symbol.";
        return false;
    }
    for (const auto& u : users_) {
        if (u.getUsername() == username) {
            if (error) *error = "Username already exists.";
            return false;
        }
    }
    users_.emplace_back(username, User::hashPassword(password), role, employeeId);
    save();
    return true;
}

const User* AuthManager::getCurrentUser() const {
    if (currentUsername_.empty()) return nullptr;
    for (const auto& u : users_) {
        if (u.getUsername() == currentUsername_) return &u;
    }
    return nullptr;
}

bool AuthManager::canManage() const {
    const User* u = getCurrentUser();
    return u && (u->getRole() == UserRole::Admin || u->getRole() == UserRole::Manager);
}

std::vector<std::string> AuthManager::describeUsers() const {
    std::vector<std::string> out;
    for (const auto& u : users_) out.push_back(u.toCSV());
    return out;
}
