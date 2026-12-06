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
## 4 Verification             (method per requirement id)
## 5 Appendices
### 5.1 Assumptions and dependencies
### 5.2 Glossary