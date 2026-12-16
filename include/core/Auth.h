/*****************************************************************
 * Classes  : User, AuthManager
 * Module   : Login (shared entry point, not owned by any member)
 * Implemented by : Daryl Harry Bennet (107952)
 * AI usage : see AI_USAGE.md
 *
 * NOTE     : Passwords are stored as salted SHA-256 hashes
 *            (sha256$<salt>$<hash>). Legacy plaintext entries are
 *            automatically upgraded on successful login.
 *****************************************************************/
#pragma once
#include <chrono>
#include <string>
#include <unordered_map>
#include <vector>

#include "core/Types.h"

class User {
 public:
  User(std::string username, std::string password, UserRole role, std::string employeeId = "");
  const std::string& getUsername() const { return username_; }
  const std::string& getPassword() const { return password_; }
  UserRole getRole() const { return role_; }
  const std::string& getEmployeeId() const { return employeeId_; }
  bool checkPassword(const std::string& password) const;
  bool isHashed() const;
  void setPassword(std::string passwordOrHash) { password_ = std::move(passwordOrHash); }
  static std::string hashPassword(const std::string& plain);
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
  bool isLockedOut(const std::string& username, int* remainingSeconds = nullptr) const;
  bool registerUser(const std::string& username, const std::string& password,
                    UserRole role = UserRole::Staff, const std::string& employeeId = "",
                    std::string* error = nullptr);
  void logout() { currentUsername_.clear(); }
  bool isLoggedIn() const { return getCurrentUser() != nullptr; }
  const User* getCurrentUser() const;
  bool canManage() const;  // Admin or Manager
  size_t userCount() const { return users_.size(); }
  std::vector<std::string> describeUsers() const;

 private:
  struct LoginAttemptState {
    int failures = 0;
    std::chrono::steady_clock::time_point lockedUntil{};
  };

  std::string filePath_;
  std::vector<User> users_;
  std::string currentUsername_;
  std::unordered_map<std::string, LoginAttemptState> attempts_;
};
