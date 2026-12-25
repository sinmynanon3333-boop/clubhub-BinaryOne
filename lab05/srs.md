# ITC Club Hub · Software Requirements Specification
Structure adapted from ISO/IEC/IEEE 29148:2018

| Version | Date | Author | Change |
|---------|------|--------|--------|
| 0.1 | 2026-10-12 | CounterBlock | First draft from requirements.md |
| 1.0 | 2026-12-12 | CounterBlock | New udpate |

## 1 Introduction 
### 1.1 Purpose
 This Software Requirements Specification (SRS) defines the functional and non-functional requirements for ITC Club Hub, a command line application designed to assist with the management of student clubs and their events at the Institute of Technology of Cambodia (ITC). It forms a common point of reference for the project supervisor. The developers will use it to build the system, the testers will use it to design their acceptance and verification tests and the Product Owner and client will use it to confirm the agreed scope and expected behaviour.
### 1.2 Scope
**In scope**
  - Maintain club records. including club name and basic description.
  - Create, view, update and cancel club events.
  - Allow students to register for an event and cancel their own registration.
  - Enforce event capacity and maintain a waiting list when an event is full.
  - Record and view check-in/attendance.
  - Search and list clubs, events and registrations.
  - Store project data in local CSV or JSON files.
  - Provide a text-based command-line interface(CLI).

**Out of scope**
  - Native Android, iOS or web application.
  - Online payment, ticket sales or refunds.
  - Integration with ITC student information systems, Moodle, Telegram or external identity providers.
  - QR-code scanning, GPS tracking, biometric identification or automated access gates.
  - Sending email or push notification through external services.
  - Cloud hosting, multi-campus deployment and real-time synchronize between multiple computers.
  - Predicting event attendance or recommending clubs using AI.
### 1.3 Product overview
**Users:** Organisers (club officers), Members(students) and the Administrator (Product Owner's team).

**Main functions:** create and cancel events, register and un register members, manage the waiting list, check in participants, export attendance list.

**Limitations:** single computer, one user at a time, data kept in local files.
### 1.4 Definitions
|**Term**|**Meaning**|
|--------|-----------|
|Club|A student organisation with a name, an id and at least one Organiser|
|Event| A dated activity of one Club with a capacity|
|Registration| A member's confirmed place in an Event|
|Check-in|Recording that a registered Member arrived at the Event|
|Waiting list|Ordered queue of Members waiting for a free place|
|Administrator|A user who maintains ITC Club Hub, creates Clubs, assigns organisers and manages the data files|
|Organiser|A member who may create and manage event of a club|
|Member|A student known to the system by student id|
|Functional requirement(FR)| A statement describing a service or behaviour the system shall provide.|
|Non-functional requirement(NFR)|A measurable requirement describing a quality attribute or constraint.|
|Personal data|Information that identifies or can be linked to an individual, such as name, phone or email.|

## 2 References
- **R1** Lab-01 project artefacts and repository structure, ITC Club Hub.
- **R2** Lab-02 · Quality Attribute Scenarios for ITC Club Hub.
- **R3** ADR-001 · Application Types for ITC Club Hub.
- **R4** Lab-03 · Data Inventory for ITC Club Hub.
- **R5** Accessibility Checklist · ITC Club Hub (Planned Web and Mobile PWA UI).
- **R6** V-Model Traceability · Requirement REQ-12.
- **R7** Requirements (Classified) · ITC Club Hub.
- **R8** Interview Notes · ITC Club Hub
- **R9** Process Comparison · Team CounterBlock
- **R10** ISO/IEC/IEEE 29148:2018 Systems and Software Engineering – Life Cycle Processes – Requirements Engineering.
## 3 Specific requirements
### 3.1 External interfaces
**User interface**

The system shall provide a text-based CLI. Users shall select an operation through a displayed menu or documented command syntax. Each operation shall display either a successful result or a clear validation/error message.

**Proposed command set**
|**command**|**Purpose**|
|-----------|-----------|
|help|Display available commands and usage.|
|clubs list|Display registered clubs.|
|events list|Display events and their status.|
|events view <event-id>|Display details for one event.|
|events create|Create an event (organiser/admin only).|
|events update <event-id>|Update an event (organiser/admin only).|
|events cancel <event-id>|Cancel an event (Organiser/admin only).|
|register <event-id>|Register the current student for an event.|
|unregister <event-id>|Cancel the current student's registration.|
|registration <event-id>|Display registration to an authorised organiser.|
|checkin <event-id> <student-id>|Record attendance (organiser/admin only).|

**File interface**
  - students.csv stores student records. Proposed fields: studentId, name, phone, email.
  - registration.csv stores event registration and attendance information. Proposed fields: registrationId, studentId, eventId, registrationDate, status, attendance.
  - An event data file shall store event ID, club ID, description, date/time, venue, capacity and status.
  - CSV headers and field order shall be documented. If JSON is selected instead, the equivalent field names and data types shall be documented.
  - The system shall report a file read/write error without silently treating corrupted or missing data as valid empty data.
### 3.2 Functions
- **FR-01 Event List** The system shall list the published events of all clubs sorted by start date.
  - Priority: Must
  - Source: UR-01,FR-01
  - Verification: Test
- **FR-02 Event Registration** The system shall allow a student to register for a published event that has available capacity.
  - Priority: Must
  - Source: UR-02,FR-02
  - Verification: Test
- **FR-03 Capacity Enforcement** The system shall prevent the number of confirmed registration from exceding the event capacity.
  - Priority: Must
  - Source: UR-02,FR-03
  - Verification: Automated boundary test
- **FR-04 Waiting List** The system shall add a student to the waiting list when an event is full and shall offer a free place to the first student on the waiting list.
  - Priority: Must
  - Source: UR-03,FR-04
  - Verification: Test
- **FR-05 Registration Cancellation** The system shall allow a student to cancel a registration up to 24 hours before the event start time.
  - Priority: Must
  - Source: UR-04,FR-05
  - Verification: Automated boundary test
- **FR-06 Late Cancellation Rejection** The system shall reject cancellation requests submitted after the cancellation deadline and display the deadline to the student.
  - Priority: Must
  - Source: UR-04,FR-06
  - Verification: Automated boundary test
- **FR-07 Seat Release** The system shall set a registration status to Cancelled and increase event availability by one seat after a valid cancellation.
  - Priority: Must
  - Source: UR-04,FR-07
  - Verification: Test
- **FR-08 Event Creation** The system shall allow an organiser to create an event with title, start date, start time, venue, capacity, and whether venue approval or budget approval is required.
  - Priority: Must
  - Source: UR-06,FR-12
  - Verification: Test
- **FR-09 Event Approval** The system shall allow an administrator to approve, reject or unpublish an event.
  - Priority: Must
  - Source: UR-07,FR-14
  - Verification: Test
- **FR-10 Event Check-In** The system shall allow an organiser to check in a registered student and record the check-in time.
  - Priority: Must
  - Source: UR-08,FR-15
  - Verification: Demonstration
- **FR-11 Offline Check-In** The system shall store check-in records locally when they are created and preserve them after application restart.
  - Priority: Must
  - Source: UR-08,FR-16 (adapted for CLI release)
  - Verification: Test
- **FR-12 Monthly Reports** The system shall generate a monthly club report showing events, registrations, check-ins and no-shows.
  - Priority: Should
  - Source: UR-10,FR-17
  - Verification: Demonstration
- **FR-13 Search Records** The system shall allow authorised users to search clubs, events and registrations by identifier or name.
  - Priority: Should
  - Source: In-scope requirements 
  - Verification: Test
- **FR-14 Club Records Maintenance** The system shall allow an administrator to create, update and delete club records.
  - Priority: Must
  - Source: In-scope requirements
  - Verification: Test
- **FR-15 Event Update** The system shall allow an organiser or administrator to update event details before the event start time.
  - Priority: Must
  - Source: In-scope requirements
  - Verification: Test
- **FR-16 Event Cancellation** The system shall allow an organiser or administrator to cancel an event.
  - Priority: Must 
  - Source: In-scope requirements 
  - Verification: Test
- **FR-17 Attendance Export** The system shall allow an authorised administrator to export attendance records to a CSV file.
  - Priority: Should 
  - Source: Product overview 
  - Verification: Demonstration
- **FR-18 User Role Selection** The system shall require the current user role to be spedified before executing role-restricted operations.`
  - Priority: Must
  - Source: Access-control requirement
  - Verification: Test
- **FR-19 Duplicate Registration Prevention** The system shall reject a registration request when the student is already registered for the selected event.
  - Priority: Must 
  - Source: Interview Notes 
  - Verification: Automated boundary test
- **FR-20 Duplicate Check-In Prevention** The system shall reject a check-in request when the student has already been checked in for the selected event.
  - Priority: Must 
  - Source: Interview Notes 
  - Verification: Test
### 3.3 Usability
- **NFR-U01** At least 90% of first-time users shall successfully register for an event within 60 seconds.
  - Load/condition: First-time users
  - Source: QAS-03
  - Verification: User test
- **NFR-U02** The registration workflow shall require no more than four user actions after the event details page is displayed.
  - Source: QAS-03
  - Verification: User test
- **NFR-U03** The system shall display a confirmation message after a successful registration.
  - Source: QAS-03
  - Verification: Test
- **NFR-U04** The system shall provide descriptive error messages and command help text for all user interactions.
  - Source: R5 Accessibility Checklist
  - Verification: Inspection
### 3.4 Performance
- **NFR-P01** At least 95% of online check-in requests shall complete within 2 seconds.
  - Load/condition: 200 arrivals during a 10-minute period.
  - Source: QAS-02
  - Verification: Performance test
- **NFR-P02** The system shall process 200 attendee check-ins within 10 minutes.
  - Load/condition: Event entrance period
  - Source: QAS-02
  - Verification: Performance test
- **NFR-P03** Queued offline check-in records shall synchronise within 60 seconds after connectivity returns.
  - Load/condition: Recovery after network outage.
  - Source: QAS-02
  - Verification: Test
### 3.5 Reliability
- **NFR-R01** The system shall preserve all previously committed valid records when an input file is missing, unreadable or contains an invalid record.
  - Load/condition: Startup and normal operation with one deliberately missing, unreadable or malformed data file.
  - Source: Source: R7 Requirements (Classified)
  - Verification: Test.
- **NFR-R02** The system shall write each completed create, update, cancel, registration or check-in operation to persistent storage before displaying a success message.
  - Load/condition: Normal operation with writable local storage.
  - Source: Source: R7 Requirements (Classified).
  - Verification: Test and inspection.
- **NFR-R03** After an unsuccessful write operation, the system shall display an error and shall not display a success confirmation for that operation.
  - Load/condition: Simulated read-only storage or controlled write failure.
  - Source: Source: R7 Requirements (Classified).
  - Verification: Test.
- **NFR-R04** The system shall achieve at least 99.5% availability per calendar month.
  - Load/condition: Normal operation
  - Source: QAS-01
  - Verification: Analysis
- **NFR-R05** The system shall recover from temporary failures without losing confirmed registrations.
  - Load/condition: Simulated restart after failure
  - Source: QAS-01
  - Verification: Test
### 3.6 Security and privacy 
The data inventory identifies studentId, name, phone, email and attendance, with student.csv and registrations.csv. The access and retention rules below are proposed controls and must be confirmed by the client/lecturer before baseline.
- **NFR-S01 —— Data minimisation:** The system shall collect and store only studentId, name, phone and email when each field is required by an approved Club Hub function.
  - Visibility: Student may view their own profile; organisers may view only information for system administration.
  - Retention/deletion: delete or anonymise profile fields when the student account is no longer needed, subject to the institution's retention policy.
  - Verification: Inspection of data fields and test of displayed profile data.
- **NFR-S02 — Registration and attendance access:** The system shall restrict attendance, registration status and event registration details to the student concerned, the organiser responsible for that event and authorised administrators.
  - Retention/deletion: retain attendance and registration records for 12 months after the event, then delete or anonymise them unless the institution requires a longer period.
  - Verification: Role-based access tests for student, unrelated organiser and administrator accounts.
- **NFR-S03 — Contact information access:** The system shall restrict phone and email visibility to the record owner and authorised administrators, except when an organiser needs a specific contact field for an approved event-related purpose.
  - Retention/deletion: Proposed: remove contact details when the account is deleted or no longer required, subject to institutional policy.
  - Verification: Access-control test for each role and inspection of organiser views.
- **NFR-S04 — Log redaction:** The system shall exclude raw phone and email from application logs and error messages.
  - Visibility: Logs shall be accessible only to authorised administrators/developers.
  - Retention/deletion: delete operational logs after 90 days unless required for an active investigation or institutional policy.
  - Verification: Inspection of generated logs using test records containing identifiable values.
- **NFR-S05 — Role enforcement:** The system shall reject an operation when the current user's role does not have permission for that operation.
  - Load/condition: Student, organiser and administrator test accounts.
  - Source: Privacy and least-privilege principle from the Lab-03 data inventory.
  - Verification: Test.
- **NFR-S06 — Data-file protection:** The system shall restrict read and write access to the student and registration data files to the operating-system account running the authorised application and designated project administrators.
  - Load/condition: Local deployment on the supported operating system.
  - Source: Lab-03 data inventory and local-file storage constraint.
  - Verification: Inspection of file permissions and access test.
- **NFR-S07** The system shall display full studentId values to organisers only for events they manage and shall mask studentId values in reports, logs and exports that do not require identification.
  - Source: Lab-03 Data Inventory
  - Verification: Inspection
- **NFR-S08** The system shall suport deletion of student recordss according to institution-defined retention rules.
  - Source: Lab-03 Data Inventory
  - Verification: Inspection
- **NFR-S09** The system shall delete phone numbers immediately when consent is withdrawn.
  - Source: Lab-03 Data Inventory
  - Verification: Test
### 3.7 Design constraints
- **DC-01** The application shall be implemented using C++20.
- **DC-02** The project shall use CMake as its build-system generator.
- **DC-03** Persistent application records shall be stored in CSV or JSON files.
- **DC-04** The user interface shall be a command-line interface; a graphical or web interface is not part of this release.
- **DC-05** The implementation shall use the field names and data relationships agreed in the Lab-03 data inventory, or document and obtain approval for any changes.
- **DC-06** The application shall not require a paid external service or network connection for its core club, event, registration and attendance functions.
## 4 Verification
|**Requirement ID**|**Method**|
|------------------|----------|
|FR-01|Test|
|FR-02|Test|
|FR-03|Test|
|FR-04|Test|
|FR-05|Test|
|FR-06|Test|
|FR-07|Test|
|FR-08|Test|
|FR-09|Test|
|FR-10|Demonstration|
|FR-11|Test|
|FR-12|Demonstration|
|FR-13|Test|
|FR-14|Test|
|FR-15|Test|
|FR-16|Test|
|FR-17|Demonstration|
|FR-18|Test|
|FR-19|Test|
|FR-20|Test|
|NFR-U01|User Test|
|NFR-U02|User Test|
|NFR-U03|Test|
|NFR-P01|Performance Test|
|NFR-P02|Performance Test|
|NFR-P03|Performance Test|
|NFR-R01|Test|
|NFR-R02|Test and inspection|
|NFR-R03|Test|
|NFR-R04|Analysis|
|NFR-R05|Test|
|NFR-S01|Test/Inspection|
|NFR-S02|Test/Inspection|
|NFR-S03|Test/Inspection|
|NFR-S04|Test/Inspection|
|NFR-S05|Test/Inspection|
|NFR-S06|Test/Inspection|
|NFR-S07|Test/Inspection|
|NFR-S08|Test/Inspection|
|NFR-S09|Test/Inspection|
|DC-01|Inspection|
|DC-02|Inspection|
|DC-03|Inspection|
|DC-04|Inspection|
|DC-05|Inspection|
|DC-06|Inspection|
## 5 Appendices
### 5.1 Assumptions and dependencies
  **1.** ITC provides the rules for who may create clubs and event and who may act as an organiser.

  **2.** Each student has a unique studentID.

  **3.** Each event has a unique eventID and belongs to one club.

  **4.** Event capacity is a positive integer.
  
  **5.** The application uses the local computer's date and time for past-event validation. The accepted time zone and exact boundary rule must be confirmed.

  **6.** The first release is a single-instance local application; concurrent writes from multiple application instances are not supported unless added to scope.

  **7.** The client will confirm the exact registration cancellation, waiting-list ordering/promotion, event cancellation and attendance correction rules.

  **8.** The client/institution will confirm lawful purposes, role permission, retention periods and deletion procedures for each personal-data field.

  **9.** The performance targets in Section 3.3-3.5 are proposed acceptance targets and must be checked on the team's agreed test computer.

  **10.** The function requirement in Section 3.2 must be reconciled with the approved Lab-04 Task 2 requirement before baseline.

### 5.2 Glossary
|**Abbreviation/term**|**Meaning**|
|-----------------|-------|
|CLI|Command-line interface|
|C++20|The C++ language standard required for implementation|
|CMake|Cross-platform build-system generator|
|CSV|Comma-separated values file format|
|JSON|JavaScript Object Notation format|
|FR|Functional requirement|
|NFR|Non-functional requirement|
|SRS|Software Requirements Specification|
|ITC|Institute of Technology of Cambodia|
|Baseline|An approved, version-controlled set of requirements used as the reference for development and change control|
|Verification|Confirmation by test, demonstration, inspection or analysis that a requirement has been met|