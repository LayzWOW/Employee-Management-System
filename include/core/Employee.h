/*****************************************************************
 * Classes  : Employee (abstract), Cook, Manager, Attendant, Mechanic
 * Module   : Employee Management
 * Implemented by : Daryl Harry Bennet (107952)
 * AI usage : see AI_USAGE.md
 *
 * OO notes : Employee is the abstract superclass (abstraction).
 *            Data members are private (encapsulation).
 *            Subclasses override getRole(), getAllowance(),
 *            displayProfile() and (Manager) calculatePay()
 *            (polymorphism).  calculatePay() is overloaded.
 *****************************************************************/
#pragma once
#include <memory>
#include <string>
#include <vector>

#include "core/Types.h"

struct ContactInfo {
    std::string personalEmail;
    std::string mobile;
    std::string emergencyContactName;
    std::string emergencyContactPhone;
};

struct Address {
    std::string street;
    std::string city;
    std::string state;
    std::string postalCode;
    std::string country;
};

struct EmployeeDocument {
    std::string docId;
    std::string fileName;
    std::string fileType;   // PDF, JPG, PNG
    std::string expiryDate; // YYYY-MM-DD, optional
};

class LeaveRequest;
class Roster;

class Employee {
    public:
        Employee() = default;
        Employee(std::string id, std::string firstName, std::string lastName, double salary);
        Employee(std::string id, std::string firstName, std::string lastName, double salary,
                ShiftType defaultShift, std::string detail = "",
                EmployeeStatus status = EmployeeStatus::Active);
        virtual ~Employee() = default;

        // Getters
        const std::string& getId() const { return id_; }
        const std::string& getFirstName() const { return firstName_; }
        const std::string& getLastName() const { return lastName_; }
        std::string getFullName() const { return firstName_ + " " + lastName_; }
        double getSalary() const { return salary_; }
        ShiftType getDefaultShift() const { return defaultShift_; }
        EmployeeStatus getStatus() const { return status_; }
        const std::string& getDetail() const { return detail_; }
        bool isActive() const { return status_ == EmployeeStatus::Active; }

        // Setters (validate their input)
        void setFirstName(const std::string& v);
        void setLastName(const std::string& v);
        void setSalary(double v);
        void setDefaultShift(ShiftType s) { defaultShift_ = s; }
        void setStatus(EmployeeStatus s) { status_ = s; }
        void setDetail(const std::string& v);

        // Contact, Address, Documents (FR-EMP-004, 005, 009, 010)
        const ContactInfo& getContactInfo() const { return contact_; }
        void setContactInfo(const ContactInfo& c) { contact_ = c; }
        const Address& getAddress() const { return address_; }
        void setAddress(const Address& a) { address_ = a; }
        void addDocument(const EmployeeDocument& doc) { documents_.push_back(doc); }
        const std::vector<EmployeeDocument>& getDocuments() const { return documents_; }
        std::vector<EmployeeDocument> getExpiringDocuments(const std::string& currentDate) const;

        // Polymorphic interface (overridden by subclasses)
        virtual EmployeeRole getRole() const = 0;
        virtual std::string getDetailLabel() const = 0;
        virtual double getAllowance() const = 0;
        virtual double calculatePay() const;            // OVERLOAD 1 (virtual, Manager overrides)
        virtual void performDuties() const = 0;
        virtual std::string displayProfile() const;     // subclasses extend it

        void updateProfile(const std::string& firstName, const std::string& lastName);
        void updateProfile(double salary);
        void updateStatus(const std::string& status, const std::string& reason = "");

        // OVERLOAD 2: pay including overtime hours (rate x1.5)
        double calculatePay(double overtimeHours) const;
        double hourlyRate() const { return salary_ / 160.0; }

        std::string getRoleName() const { return Types::toString(getRole()); }
        std::string toCSV() const;

        // Factory helpers
        static std::unique_ptr<Employee> create(EmployeeRole role, const std::string& id,
                const std::string& first, const std::string& last,
                double salary, ShiftType shift,
                const std::string& detail,
                EmployeeStatus status = EmployeeStatus::Active);
        static std::unique_ptr<Employee> fromCSV(const std::string& line);

    private:
        std::string id_;
        std::string firstName_;
        std::string lastName_;
        double salary_;
        ShiftType defaultShift_;
        std::string detail_;
        EmployeeStatus status_;
        ContactInfo contact_;
        Address address_;
        std::vector<EmployeeDocument> documents_;
};

class Cook : public Employee {
    public:
        using Employee::Employee;
        using Employee::calculatePay;
        Cook(std::string id, std::string fName, std::string lName, double salary, std::string certNo);
        EmployeeRole getRole() const override { return EmployeeRole::Cook; }
        std::string getDetailLabel() const override { return "Food handling cert expiry"; }
        double getAllowance() const override { return 100.0; }  // meal allowance
        void performDuties() const override {}
        std::string displayProfile() const override;

        bool checkCertExpiry(const std::string& currentDate) const;
        void assignKitchenStation(const std::string& station);
        const std::string& getFoodSafetyCertNo() const { return foodSafetyCertNo_; }
        const std::string& getCertExpiryDate() const { return certExpiryDate_; }
        const std::string& getKitchenStation() const { return kitchenStation_; }
        double getHygieneScore() const { return hygieneScore_; }

    private:
        std::string foodSafetyCertNo_;
        std::string certExpiryDate_;
        std::string kitchenStation_;
        double hygieneScore_ = 100.0;
};

class Manager : public Employee {
    public:
        using Employee::Employee;
        using Employee::calculatePay;
        Manager(std::string id, std::string fName, std::string lName, double salary, std::string dept);
        EmployeeRole getRole() const override { return EmployeeRole::Manager; }
        std::string getDetailLabel() const override { return "Supervised group"; }
        double getAllowance() const override { return managementAllowance_; }  // supervisory allowance
        double calculatePay() const override;                   // adds 10% performance bonus
        void performDuties() const override {}
        std::string displayProfile() const override;

        void approveLeave(LeaveRequest* leave, bool isApproved) const;
        void overrideShift(Roster* roster, const std::string& employeeId, const std::string& date,
                ShiftType newShiftType) const;
        const std::string& getDepartmentName() const { return departmentName_; }
        void setDepartmentName(const std::string& name) { departmentName_ = name; }
        double getApprovalLimit() const { return approvalLimit_; }
        void setApprovalLimit(double limit) { approvalLimit_ = limit; }
        int getSubordinateCount() const { return subordinateCount_; }
        void setSubordinateCount(int count) { subordinateCount_ = count; }

    private:
        std::string departmentName_;
        double managementAllowance_ = 500.0;
        double approvalLimit_ = 0.0;
        int subordinateCount_ = 0;
};

class Attendant : public Employee {
    public:
        using Employee::Employee;
        using Employee::calculatePay;
        Attendant(std::string id, std::string fName, std::string lName, double salary, std::string area);
        EmployeeRole getRole() const override { return EmployeeRole::Attendant; }
        std::string getDetailLabel() const override { return "Workstation area"; }
        double getAllowance() const override { return 50.0; }  // uniform allowance
        void performDuties() const override {}
        std::string displayProfile() const override;

        void updateWorkStation(const std::string& area);
        void logCustomerFeedback(double rating);
        const std::string& getWorkStationArea() const { return workStationArea_; }
        double getCustomerRating() const { return customerRating_; }
        const std::string& getUniformSize() const { return uniformSize_; }
        bool isTrainingCompleted() const { return trainingCompleted_; }

    private:
        std::string workStationArea_;
        double customerRating_ = 5.0;
        std::string uniformSize_;
        bool trainingCompleted_ = false;
};

class Mechanic : public Employee {
    public:
        using Employee::Employee;
        using Employee::calculatePay;
        Mechanic(std::string id, std::string fName, std::string lName, double salary, std::string toolID);
        EmployeeRole getRole() const override { return EmployeeRole::Mechanic; }
        std::string getDetailLabel() const override { return "Toolset"; }
        double getAllowance() const override { return 150.0; }  // tool allowance
        void performDuties() const override {}
        std::string displayProfile() const override;

        void assignToolSet(const std::string& toolID);
        void logOvertime(double hours);
        void logOvertime(double hours, const std::string& reason);
        const std::string& getToolSetID() const { return toolSetID_; }
        const std::string& getCertLevel() const { return certLevel_; }
        double getOvertimeRate() const { return overtimeRate_; }
        double getOvertimeHours() const { return overtimeHours_; }

    private:
        std::string toolSetID_;
        std::string certLevel_;
        double overtimeRate_ = 1.5;
        double overtimeHours_ = 0.0;
};
