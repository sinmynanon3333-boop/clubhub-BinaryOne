# ITC Club Hub · Software Requirements Specification
Structure adapted from ISO/IEC/IEEE 29148:2018

| Version | Date | Author | Change |
|---------|------|--------|--------|
| 0.1 | 2026-10-12 | CounterBlock | First draft from requirements.md |

## 1 Introduction
### 1.1 Purpose
 This Software Requirements Specification (SRS) defines the funsction and non-function requirements for ITC Club Hub, a command line application designed to assist with the management of student clubs and their events at the Institute of Technology of Cambodia (ITC). It forms a common point of reference for the project supervisor. The developers will use it to build the system, the testers will use it to design their acceptance and verification tests and the Product Owner and client will use it to comfirm the agreed scope and expected behaviour.
### 1.2 Scope              (in scope / out of scope)
**In scope**
  - Maintain club records. including club name and basic description.
  - Create, view, update and cancel club events.
  - Allow students to register for an event and cancel their own registration.
  - Enforce event capacity and maintain a waiting list when an event is full.
  - Record and view check-in/attendance.
  - Search and list clubs, events and registrations.
  - Store project data in local CSV or JSON files.
  - Proivde a text-based command-line interface(CLI).

**Out of scope**
  - Native Android, iOS or we application.
  - Online payment, ticket sales or refunds.
  - Integration with ITC student information systems, Moodle, Telegram or external identity providers.
  - QR-code scanning, GPS tracking, biometric identification or automated access gates.
  - Sending email or push notification through external services.
  - Cloud hosting, multi-campus deployment and real-time synchronize between multiple computers.
  - Predicting event attendance or recommneding clubs using AI.
### 1.3 Product overview   (users, main functions, limitations)
**Users:** Organisers (club officers), Members(students) and the Administrator (Producat Owner's team).

**Main functions:** create and cancel events, register and un register members, manage the waiting list, check in participants, export attendance list.

**Limitations:** single computer, one user at a time, data kept in local files.
### 1.4 Definitions
|**Term**|**Meaning**|
|--------|-----------|
|Club|A student organisation with a anme, an id and at least one Organiser|
|Event| A dated activity of one Club with a capacity|
|Registration| A member's confirmed place in an Event|
|Check-in|Recording that a registered Member arrived at the Event|
|Waiting list|Ordered queue of Membrs waiting for a free place|
|Administrator|A user who maintains ITC Club Hub, creates Clubes, assigns organisers and manages the data files|
|Organiser|A member who may create and manage event of a club|
|Member|A student known to the system by student id|
|Functional requirement(FR)| A statement describing a service or behaviour the system shall provide.|
|Non-functioonal requirment(NFR)|A measurable requirement describing a quality attribute or constraint.|
|Personal data|Information that identifies or can be linked to an individual, such as name, phone or email.|

## 2 References            (lab01 to lab04 files, ISO/IEC/IEEE 29148:2018)
## 3 Specific requirements
### 3.1 External interfaces   (CLI commands, CSV or JSON files)
### 3.2 Functions
- FR-01 The system shall ...
  Priority: Must · Source: N-.., UR-.. · Verification: test
### 3.3 Usability (interaction capability)
### 3.4 Performance
### 3.5 Reliability
### 3.6 Security and privacy   (from the lab03 data inventory)
### 3.7 Design constraints
- **DC-01** The application shall be implemented useing C++20.
- **DC-02** the project shall use CMake as its build-system generator.
- **DC-03** Persistent applicaiton records shall be stored in CSV or JSON files.
- **DC-04** The user interface shall be a command-line interface; a graphical or web interface is not part of this release.
- **DC-05** The implementation shall use the field anmes and data relationships agreed in the Lab-03 data inventory, or document and obtain approval for any changes.
- **DC-06** The application shall not require a paid external service or network connection for its core club, evnt, registratiion and attendance functions.
## 4 Verification             (method per requirement id)
## 5 Appendices
### 5.1 Assumptions and dependencies
  **1.** ITC provides the rules for who may create clubs and event and who may act as an organiser.

  **2.** Each student has a unique studentID.

  **3.** Each event has a unique eventID and belongs to one club.

  **4.** Event capacity is a positivve integer.
  
  **5.** Teh application uses the local computer's date and time for past-event validation. The accepted tiem zone and exact boundary rule must be comfirmed.

  **6.** The first release is a single-instance local applicaiton; concurrent writes from multiple application instances are not supported unless added to scope.

  **7.** The client will comfirm the exact registration cancellation, waiting-list ordering/promotion, event cancellation and attendance correction rules.

  **8.** The client/institution will comfirm lawful purposes, role permission, retention periods and deletion procedures for each personal-data field.

  **9.** The performance targets in Section 3.3-3.5 are proposed acceptance targets and must be checked on the team's agreed test computer.

  **10.** The function requirement in Section 3.2 must be reconciled with the approved Lab-04 Task 2 requirement before baseline.

### 5.2 Glossary
|Abbreviation/term|Meaning|
|-----------------|-------|
|CLI|Command-line interface|
|C++20|The C++ language standard required for implementation|
|CMake|Cross-plateform build-system generator|
|CSV|Comma-seperated values file format|
|JSON|JavaScript Object Notation format|
|FR|Functional requirement|
|NFR|Non-functional requirement|
|SRS|Software Requirements Specification|
|ITC|Institute of Technology of Cambodia|
|Baseline|An approved, version-controlled set of requirements used as the reference for development and change control|
|Verification|Confirmation by test, demonstration, inspection or analysis that a requirement has been met|