/*****************************************************************
 * Classes  : Shift (abstract), MorningShift, AfternoonShift
 * Module   : Shift Scheduling
 * Implemented by : Daryl Harry Bennet (107952)
 * AI usage : see AI_USAGE.md
 *
 * OO notes : Only two shift periods exist (FR-SFT-001).  Each
 *            subclass overrides the pure virtual methods.
 *****************************************************************/
#pragma once
#include <memory>
#include <string>

#include "core/Types.h"

class Shift {
 public:
  virtual ~Shift() = default;
  virtual ShiftType getType() const = 0;
  virtual std::string getName() const = 0;
  virtual std::string getStartTime() const = 0;  // "HH:MM"
  virtual std::string getEndTime() const = 0;
  virtual int getStandardHours() const { return 8; }
  std::string describe() const;

  static std::unique_ptr<Shift> create(ShiftType type);
};

class MorningShift : public Shift {
 public:
  ShiftType getType() const override { return ShiftType::Morning; }
  std::string getName() const override { return "Morning"; }
  std::string getStartTime() const override { return "06:00"; }
  std::string getEndTime() const override { return "14:00"; }
};

class AfternoonShift : public Shift {
 public:
  ShiftType getType() const override { return ShiftType::Afternoon; }
  std::string getName() const override { return "Afternoon"; }
  std::string getStartTime() const override { return "14:00"; }
  std::string getEndTime() const override { return "22:00"; }
};
