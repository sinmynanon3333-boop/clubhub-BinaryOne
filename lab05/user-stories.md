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

## 3. Browsing & Filtering Events

### US-06 · Browse upcoming published events
**As a** student **I want** to view a list of upcoming published events with remaining seat counts  
**so that** I can see which campus activities are open to join.  
Priority: TBD · Source: FR-06 · Size: TBD

```gherkin
Scenario: View upcoming events with available seats
  Given the current time is "2026-10-10 10:00"
  And event "Intro to ROS" starts at "2026-10-15 17:00" with status "Published", capacity 30, and 12 registrations
  And event "Summer Picnic" started at "2026-08-20 12:00" with status "Published"
  When I browse upcoming events
  Then "Intro to ROS" is listed showing "18 seats remaining"
  And past event "Summer Picnic" is not included in the list

Scenario: No upcoming events exist
  Given 0 future events exist with status "Published"
  When I browse upcoming events
  Then the message "No upcoming events found" is displayed
```

### US-07 · Filter events by club or keyword
**As a** student **I want** to filter upcoming events by club name or keyword  
**so that** I can quickly find events that match my interests.  
Priority: TBD · Source: FR-07 · Size: TBD

```gherkin
Scenario: Filter events by matching keyword
  Given upcoming events "Intro to ROS", "Python Workshop", and "ROS Navigation" exist
  When I filter upcoming events with keyword "ROS"
  Then 2 events are returned: "Intro to ROS" and "ROS Navigation"

Scenario: Filter returns no matches
  Given upcoming events "Intro to ROS" and "Python Workshop" exist
  When I filter upcoming events with keyword "Photography"
  Then 0 events are returned
  And the message "No events match your filter" is displayed
```

---

## 4. Event Registration & Waiting List

### US-08 · Register for an upcoming event
**As a** student **I want** to register for an upcoming event  
**so that** my seat is reserved before capacity is reached.  
Priority: TBD · Source: FR-08 · Size: TBD

```gherkin
Scenario: Successful registration for an open future event
  Given the current time is "2026-10-10 10:00"
  And event "Intro to ROS" starts at "2026-10-15 17:00" with capacity 30 and 29 registered students
  And student "S2001" is not registered for "Intro to ROS"
  When student "S2001" registers for "Intro to ROS"
  Then a registration record is created for "S2001" with status "Registered"
  And the registered count for "Intro to ROS" becomes 30
  And the confirmation message "Seat confirmed for Intro to ROS" is displayed

Scenario: Event is full prompts for waiting list
  Given the current time is "2026-10-10 10:00"
  And event "Intro to ROS" starts at "2026-10-15 17:00" with capacity 30 and 30 registered students
  And student "S2002" is not registered for "Intro to ROS"
  When student "S2002" attempts to register for "Intro to ROS"
  Then standard registration is rejected with prompt "Event is full. Would you like to join the waiting list?"
  And the registered count for "Intro to ROS" remains 30

Scenario: Student already registered shows duplicate warning
  Given the current time is "2026-10-10 10:00"
  And event "Intro to ROS" starts at "2026-10-15 17:00" with capacity 30 and 15 registered students
  And student "S2001" already has status "Registered" for "Intro to ROS"
  When student "S2001" attempts to register for "Intro to ROS" again
  Then the registration is rejected with warning "Duplicate registration: Student is already registered for this event"
  And the registered count for "Intro to ROS" remains 15

Scenario: Event date in the past rejects registration
  Given the current time is "2026-10-15 17:01"
  And event "Intro to ROS" started at "2026-10-15 17:00" with capacity 30 and 10 registered students
  When student "S2003" attempts to register for "Intro to ROS"
  Then the registration is rejected with message "Cannot register for an event in the past"
  And the registered count for "Intro to ROS" remains 10
```

### US-09 · Join the waiting list for a full event
**As a** student **I want** to join the waiting list when an event is full  
**so that** I can be notified or offered a seat if another student cancels.  
Priority: TBD · Source: FR-09 · Size: TBD

```gherkin
Scenario: Add student to waiting list of a full event
  Given event "Intro to ROS" has capacity 30, 30 registered students, and 2 students on the waiting list
  And student "S2002" is not registered or waitlisted for "Intro to ROS"
  When student "S2002" accepts the waiting list prompt for "Intro to ROS"
  Then a waiting list entry is created for "S2002" at position 3
  And the message "Added to waiting list at position 3" is displayed

Scenario: Reject duplicate waiting list entry
  Given student "S2002" is already on the waiting list for "Intro to ROS" at position 3
  When student "S2002" attempts to join the waiting list for "Intro to ROS" again
  Then the request is rejected with message "Student is already on the waiting list for this event"
  And the waiting list size remains 3
```

### US-10 · View my registered events
**As a** student **I want** to view all events I am currently registered for  
**so that** I can track my upcoming campus schedule.  
Priority: TBD · Source: FR-10 · Size: TBD

```gherkin
Scenario: View active registrations
  Given student "S2001" has status "Registered" for "Intro to ROS" and "Python Workshop"
  And student "S2001" has status "Cancelled" for "Chess Night"
  When student "S2001" views their registered events
  Then 2 active registrations ("Intro to ROS" and "Python Workshop") are displayed with dates and locations

Scenario: No active registrations found
  Given student "S2005" has 0 registrations with status "Registered"
  When student "S2005" views their registered events
  Then the message "You have no active event registrations" is displayed
```

---

## 5. Registration Cancellation (24-Hour Boundary Rule)

### US-11 · Cancel an event registration
**As a** student **I want** to cancel my registration at least 24 hours before the event starts  
**so that** my seat is released for another student if I can no longer attend.  
Priority: TBD · Source: FR-11 · Size: TBD

```gherkin
Scenario: Cancel registration just before the 24-hour deadline (allowed boundary)
  Given event "Intro to ROS" starts at "2026-10-15 17:00" with capacity 30 and 30 registered students
  And student "S2001" has status "Registered" for "Intro to ROS"
  And the current time is "2026-10-14 16:59"
  When student "S2001" cancels their registration for "Intro to ROS"
  Then the registration status for "S2001" changes to "Cancelled"
  And the registered count for "Intro to ROS" decreases to 29

Scenario: Reject cancellation just after the 24-hour deadline (rejected boundary)
  Given event "Intro to ROS" starts at "2026-10-15 17:00" with capacity 30 and 30 registered students
  And student "S2001" has status "Registered" for "Intro to ROS"
  And the current time is "2026-10-14 17:01"
  When student "S2001" attempts to cancel their registration for "Intro to ROS"
  Then the cancellation is rejected with message "Cannot cancel within 24 hours of event start"
  And the registration status for "S2001" remains "Registered"
  And the registered count for "Intro to ROS" remains 30
```

---

## 6. Event Reminders

### US-12 · Send 24-hour event reminders
**As an** organiser **I want** the system to generate reminders for registered students 24 hours before an event starts  
**so that** no-show rates are reduced.  
Priority: TBD · Source: FR-12 · Size: TBD

```gherkin
Scenario: Queue reminders for registered students only
  Given event "Intro to ROS" starts at "2026-10-15 17:00"
  And 22 students have status "Registered" and 3 students have status "Cancelled"
  And the current time is "2026-10-14 17:00"
  When the reminder job runs for "Intro to ROS"
  Then 22 reminder notifications are queued for the "Registered" students
  And 0 reminders are queued for the "Cancelled" students

Scenario: Prevent duplicate reminders on repeated run
  Given reminders have already been sent for event "Intro to ROS"
  When the reminder job runs again for "Intro to ROS"
  Then 0 new reminders are queued
  And the system logs "Reminders already sent for Intro to ROS"
```

---

## 7. Event Check-In

### US-13 · Check in registered students at the door
**As an** organiser **I want** to check in students by student ID when they arrive  
**so that** I can verify reservations and eliminate long entrance queues.  
Priority: TBD · Source: FR-13 · Size: TBD

```gherkin
Scenario: Check in a registered student
  Given event "Intro to ROS" is active and student "S2001" has status "Registered"
  When I check in student "S2001" for "Intro to ROS"
  Then the registration status for "S2001" changes to "Checked-In"
  And the check-in count increases by 1 with message "Check-in successful: S2001"

Scenario: Reject check-in for an unregistered student
  Given event "Intro to ROS" is active and student "S2099" has no registration for "Intro to ROS"
  When I attempt to check in student "S2099" for "Intro to ROS"
  Then check-in is rejected with message "Student S2099 is not registered for this event"

Scenario: Reject duplicate check-in
  Given student "S2001" already has status "Checked-In" for "Intro to ROS"
  When I attempt to check in student "S2001" for "Intro to ROS" again
  Then check-in is rejected with message "Student S2001 is already checked in"
```

### US-14 · View live check-in progress
**As an** organiser **I want** to see how many registered students have checked in versus total registrations  
**so that** I know when most attendees have arrived before starting the event.  
Priority: TBD · Source: FR-14 · Size: TBD

```gherkin
Scenario: Display live check-in ratio
  Given event "Intro to ROS" has 30 students with status "Registered" or "Checked-In"
  And 24 of those students have status "Checked-In"
  When I view the check-in summary for "Intro to ROS"
  Then the display shows "24 / 30 checked in (80%)"

Scenario: Display summary when no students have arrived yet
  Given event "Intro to ROS" has 30 students with status "Registered" and 0 with status "Checked-In"
  When I view the check-in summary for "Intro to ROS"
  Then the display shows "0 / 30 checked in (0%)"
```

---

## 8. Attendance & Reports

### US-15 · Export event attendance roster
**As an** organiser **I want** to export the final attendance list for a completed event  
**so that** I have an accurate record of attendees and no-shows.  
Priority: TBD · Source: FR-15 · Size: TBD

```gherkin
Scenario: Export roster showing Attended and No-Show counts
  Given event "Intro to ROS" has ended
  And 25 students have status "Checked-In" and 5 students remained "Registered"
  When I export the attendance roster for "Intro to ROS"
  Then a roster report is generated listing 25 students as "Attended" and 5 students as "No-Show"

Scenario: Reject attendance export before the event starts
  Given event "Intro to ROS" starts at "2026-10-15 17:00" and the current time is "2026-10-15 14:00"
  When I attempt to export the attendance roster for "Intro to ROS"
  Then the export is rejected with message "Attendance roster is only available once the event begins"
```

### US-16 · Generate campus-wide club activity report
**As an** admin **I want** to generate a summary report of active clubs, events held, and total attendance within a date range  
**so that** I can evaluate student engagement and allocate campus funding.  
Priority: TBD · Source: FR-16 · Size: TBD

```gherkin
Scenario: Generate summary report for a valid date range
  Given "Robotics Club" held 3 events with 75 total check-ins between "2026-09-01" and "2026-12-01"
  And "Chess Club" held 2 events with 40 total check-ins in the same period
  When I generate the campus activity report from "2026-09-01" to "2026-12-01"
  Then the report shows 2 active clubs, 5 total events, and 115 total check-ins

Scenario: Reject invalid date range
  Given I enter start date "2026-12-01" and end date "2026-09-01"
  When I attempt to generate the campus activity report
  Then report generation is rejected with message "Start date must be before end date"
```

### US-17 · Flag events with high no-show rates
**As an** admin **I want** to view completed events where the no-show rate exceeded 40%  
**so that** I can follow up with club leaders on capacity and attendance planning.  
Priority: TBD · Source: FR-17 · Size: TBD

```gherkin
Scenario: List events exceeding the 40% no-show threshold
  Given completed event "Movie Night" had 50 registrations and 20 check-ins (60% no-show)
  And completed event "Intro to ROS" had 30 registrations and 25 check-ins (16.7% no-show)
  When I run the high no-show audit report
  Then 1 event ("Movie Night" with "60% no-show") is listed
  And "Intro to ROS" is excluded from the flagged list

Scenario: No events exceed the threshold
  Given all completed events had a no-show rate of 40% or less
  When I run the high no-show audit report
  Then 0 events are listed and the message "No events exceeded the 40% no-show threshold" is displayed
```

---

## 9. INVEST Quality Check

| INVEST | US-08 · Register for an upcoming event | US-11 · Cancel an event registration | US-13 · Check in registered students at the door |
| :--- | :--- | :--- | :--- |
| **Independent** | Needs a published event (US-03) to exist, but can be built and demonstrated independently using seeded test event data. | Needs an active registration (US-08) to exist, yet can be developed and tested separately from reminders or check-in. | Needs registrations to exist (US-08), but can be implemented and verified independently with pre-loaded test registrations. |
| **Negotiable** | The exact confirmation output format is negotiable with the Product Owner, while capacity, duplicate, and past-date rules are fixed. | The wording of the rejection notice is flexible, whereas the strict 24-hour cutoff policy is fixed by campus rules. | Whether student IDs are typed or scanned is open to negotiation, while the rule that only registered students may check in is fixed. |
| **Valuable** | Delivers core student value by letting students reserve seats fairly while preventing room overcrowding. | Frees up seats before the event when plans change so other students can attend and no-shows decrease. | Speeds up door entry for organisers and captures accurate attendance counts in real time. |
| **Estimable** | All three validation checks (capacity, duplicate, past timestamp) are explicitly defined, allowing the team to size it at 5 points. | The logic is a single timestamp comparison (`eventStart - now >= 24h`) plus a status update, sized cleanly at 3 points. | Lookup by student ID and state transition (`Registered` to `Checked-In`) are clear, sized at 5 points. |
| **Small** | Covers only single-event registration; waiting list enrollment (US-09) and cancellation (US-11) are split out so it stays under 8 points. | Handles only student-initiated cancellation and seat release, fitting comfortably within a single sprint (3 points). | Focuses strictly on individual check-in at the door; live progress (US-14) and roster exports (US-15) are separate stories. |
| **Testable** | Verified by four concrete Gherkin scenarios testing open seats, full capacity (30/30), duplicate ID, and past event time. | Explicitly verified on both sides of the 24-hour boundary (`16:59` succeeds vs. `17:01` fails for a `17:00` event). | Verified by three concrete scenarios covering a registered student, an unregistered student, and a duplicate check-in. |
---