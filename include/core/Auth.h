/*****************************************************************
 * Classes  : User, AuthManager
 * Module   : Login (shared entry point, not owned by any member)
 * Implemented by : Daryl Harry Bennet (107952)
 * AI usage : see AI_USAGE.md
 *
 * NOTE     : Passwords are stored in plain text because this is a
 *            classroom demo.  A real system must hash them
 *            (Argon2 or bcrypt, see NFR-SEC-003).
 *****************************************************************/
#pragma once
#include <string>
#include <vector>

#include "core/Types.h"

class User {
 public:
  User(std::string username, std::string password, UserRole role, std::string employeeId = "");
  const std::string& getUsername() const { return username_; }
  const std::string& getPassword() const { return password_; }
  UserRole getRole() const { return role_; }
  const std::string& getEmployeeId() const { return employeeId_; }
  bool checkPassword(const std::string& password) const { return password_ == password; }
  std::string toCSV() const;

 private:
  std::string username_;
  std::string password_;
  UserRole role_;
  std::string employeeId_;  // linked employee profile (may be empty)
};

class AuthManager {
 public:
  explicit AuthManager(std::string filePath);

  void load();
  void save() const;
  void seedDefaults();

  bool login(const std::string& username, const std::string& password);
  bool registerUser(const std::string& username, const std::string& password,
                    UserRole role = UserRole::Staff, const std::string& employeeId = "",
                    std::string* error = nullptr);
  void logout() { current_ = nullptr; }
  bool isLoggedIn() const { return current_ != nullptr; }
  const User* getCurrentUser() const { return current_; }
  bool canManage() const;  // Admin or Manager
  size_t userCount() const { return users_.size(); }
  std::vector<std::string> describeUsers() const;

 private:
  std::string filePath_;
  std::vector<User> users_;
  const User* current_ = nullptr;
};
