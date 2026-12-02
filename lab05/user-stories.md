# User Stories — Campus Club & Event Management System

## 1. Club Registration & Approval

### US-01 · Register a club
**As a** club leader **I want** to register my club  
**so that** it can publish events once it is approved.  
Priority: TBD · Source: FR-01 · Size: TBD

```gherkin
Scenario: New club is pending approval
  Given no club named "Robotics Club" exists in the system
  When I submit a club registration for "Robotics Club" with description "Build and program robots" and student ID "S1001"
  Then the club status is set to "Pending"
  And the admin sees "Robotics Club" in the list of pending clubs

Scenario: Duplicate club name is rejected
  Given a club named "Robotics Club" already exists with status "Approved"
  When I submit a club registration for "Robotics Club" with description "Hardware projects" and student ID "S1002"
  Then the registration is rejected with message "Club name already used"
  And the total number of clubs named "Robotics Club" remains 1
```

### US-02 · Approve or reject a club registration
**As an** admin **I want** to review pending club registrations and approve or reject them  
**so that** only verified campus clubs can publish events.  
Priority: TBD · Source: FR-02 · Size: TBD

```gherkin
Scenario: Approve a pending club
  Given club "Robotics Club" exists with status "Pending"
  When I approve "Robotics Club"
  Then the status of "Robotics Club" changes to "Approved"
  And the confirmation message "Club Robotics Club approved" is displayed

Scenario: Reject a pending club with a reason
  Given club "Unverified Society" exists with status "Pending"
  When I reject "Unverified Society" with reason "Missing faculty sponsor"
  Then the status of "Unverified Society" changes to "Rejected"
  And the rejection reason "Missing faculty sponsor" is recorded
```

---