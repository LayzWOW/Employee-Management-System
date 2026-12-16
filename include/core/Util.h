/*****************************************************************
 * File     : Util.h
 * Purpose  : Small helpers: strings, dates, times, files, money
 * Implemented by : Daryl Harry Bennet (107952)
 * AI usage : see AI_USAGE.md
 *****************************************************************/
#pragma once
#include <string>
#include <vector>

namespace Util {
std::string trim(const std::string& s);
std::vector<std::string> split(const std::string& s, char delim);
std::string sanitize(const std::string& s);  // trims and removes commas/newlines (CSV safe)
std::string money(double v);                 // 2 decimals
bool parseDouble(const std::string& s, double& out);

// Dates are "YYYY-MM-DD", times are "HH:MM"
bool isValidDate(const std::string& s);
bool isValidTime(const std::string& s);
long dateToDays(const std::string& date);  // days since 1970-01-01
std::string daysToDate(long days);
int timeToMinutes(const std::string& time);  // minutes after midnight
std::string today();
std::string nowTime();

std::vector<std::string> readLines(const std::string& path);
bool writeLines(const std::string& path, const std::vector<std::string>& lines);
bool atomicWrite(const std::string& path, const std::string& content);
bool fileExists(const std::string& path);
}  // namespace Util
