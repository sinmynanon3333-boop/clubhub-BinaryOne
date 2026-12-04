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

## 2. Event Publishing & Management

### US-03 · Publish a new event
**As a** club leader **I want** to publish a new event with a title, start time, location, and maximum capacity  
**so that** students can discover and register for it.  
Priority: TBD · Source: FR-03 · Size: TBD

```gherkin
Scenario: Approved club publishes a future event
  Given "Robotics Club" has status "Approved"
  And the current time is "2026-10-01 09:00"
  When I publish event "Intro to ROS" starting "2026-10-15 17:00" at "Room 302" with capacity 30
  Then the event is created with status "Published" and 0 registered students
  And the confirmation message "Event Intro to ROS published" is displayed

Scenario: Unapproved club cannot publish an event
  Given "Chess Club" has status "Pending"
  When I attempt to publish event "Blitz Tournament" starting "2026-10-20 14:00" at "Student Hall" with capacity 20
  Then event creation is rejected with message "Club must be approved before publishing events"
  And 0 events exist for "Chess Club"

Scenario: Event with non-positive capacity is rejected
  Given "Robotics Club" has status "Approved"
  When I attempt to publish event "Hardware Lab" starting "2026-10-18 15:00" at "Lab 1" with capacity 0
  Then event creation is rejected with message "Capacity must be at least 1"
```

### US-04 · Edit an upcoming event's details
**As an** organiser **I want** to update the location or capacity of a published event  
**so that** students receive accurate logistics if room assignments or seat limits change.  
Priority: TBD · Source: FR-04 · Size: TBD

```gherkin
Scenario: Increase event capacity
  Given event "Intro to ROS" has capacity 30 and 25 registered students
  When I update the capacity of "Intro to ROS" to 40
  Then the event capacity is updated to 40
  And the remaining seat count becomes 15

Scenario: Reduce capacity below current registrations
  Given event "Intro to ROS" has capacity 30 and 25 registered students
  When I attempt to update the capacity of "Intro to ROS" to 20
  Then the update is rejected with message "New capacity cannot be less than current registrations (25)"
  And the event capacity remains 30
```

### US-05 · Cancel a published event
**As a** club leader **I want** to cancel an upcoming published event  
**so that** students know the session will not take place and registrations are closed.  
Priority: TBD · Source: FR-05 · Size: TBD

```gherkin
Scenario: Cancel an upcoming event
  Given event "Intro to ROS" has status "Published" and starts at "2026-10-15 17:00"
  And the current time is "2026-10-10 12:00"
  When I cancel event "Intro to ROS"
  Then the event status changes to "Cancelled"
  And the message "Event Intro to ROS has been cancelled" is displayed

Scenario: Reject cancellation after event start time
  Given event "Intro to ROS" has status "Published" and starts at "2026-10-15 17:00"
  And the current time is "2026-10-15 17:05"
  When I attempt to cancel event "Intro to ROS"
  Then the cancellation is rejected with message "Cannot cancel an event that has already started"
  And the event status remains "Published"
```

---