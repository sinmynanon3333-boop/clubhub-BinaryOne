# Requirements (classified) · ITC Club Hub
Version 0.1 · 2026-12-01 · Team BinaryOne


## 1. User requirements
| UR | Statement | Source Needs | Type |
|----|-----------|-------|------|
| UR-01 | A student can see the events of all clubs. | N-01 | Functional |
| UR-02 | A student can register for an event. | N-02, N-03 | Functional |
| UR-03 | A student can join a waiting list when an event is full. | N-04 | Functional |
| UR-04 | A student can cancel a registration. | N-05 | Functional |
| UR-05 | A student gets a reminder before an event they registered for. | N-06, N-07 | Functional |
| UR-06 | A club organiser can create an event with a capacity and a start time. | N-10, N-13 | Functional |
| UR-07 | An administrator can review, approve and unpublish events. | N-11 | Functional |
| UR-08 | An organiser can check students in at the event, even without a network connection. | N-14 | Functional |
| UR-09 | An organiser can contact students who did not show up. | N-15 | Functional |
| UR-10 | A club leader can see a monthly report of events and attendance. | N-?? | Functional |
| UR-11 | The system protects the personal data of students. | N-?? | Non-Functional |
| UR-12 | The system is easy and fast to use on a phone, also with a poor connection. | N-?? | Non-Functional |

## 2. System requirements
Functional requirements use "-" as the category. Decisions marked C1, C2, C3 come from `lab05/conflicts.md`.

| Id | Requirement | Refines | Business Rule Enforced |
|----|-------------|---------|----------|
| FR-01 | The system shall list the published events of all clubs, sorted by start date. | UR-01 | Only published events are displayed by start date. |
| FR-02 | The system shall let a student register for a published event that has a free place. | UR-02 | Core registration |
| FR-03 | The system shall treat the event capacity as a hard limit and reject a registration when no place is free. | UR-02 | Capacity cannot be exceeded |
| FR-04 | When an event is full, the system shall add the student to the event's waiting list and offer a freed place to the first student on the list. | UR-03 | Pre-registration for up-coming events. |
| FR-05 | The system shall let a student cancel a registration up to the cancellation deadline, which is 48 hours before the event start by default (C2). | UR-04 | Cancellation closes strictly 24 hours before event start. |
| FR-06 | The system shall reject a cancellation made after the cancellation deadline and show the deadline to the student (C2). | UR-04 | Cancellation closes strictly 24 hours before event start. |
| FR-07 | On a valid cancellation the system shall set the registration to Cancelled and free one place. | UR-04 | Cancellation releases one event place. |
| FR-08 | The system shall let an organiser set a shorter cancellation deadline for an event that needs no food or badges (C2). | UR-06 | Organisers can set shorter cancellation deadlines. |
| FR-09 | The system shall require a phone number when a student registers for an event and shall reject a registration without one (C1). | UR-02 | Phone number is required. |
| FR-10 | The system shall let an organiser send a notification by e-mail or in the app to registered students who were not checked in (C1). | UR-09 | Notifications go only to registered students not checked in. |
| FR-11 | The system shall send a reminder to every registered student 24 hours before the event start. | UR-05 | Reminders are sent 24 hours before events |
| FR-12 | The system shall let an organiser create an event with title, date, start time in 24-hour format, venue, capacity and whether the event needs a venue or budget approval (C3). | UR-06 | Events must include all required details. |
| FR-13 | The system shall publish an event of a trusted club immediately and add it to the administrator's review list, and shall hold an event of any other club, or one that needs a venue or budget, until an administrator approves it (C3). | UR-06, UR-07 | Event publication depends on club trust and approval requirements. |
| FR-14 | The system shall let an administrator approve, reject or unpublish an event (C3). | UR-07 | Only administrators can manage event approval. |
| FR-15 | The system shall let an organiser check in a registered student and record the check-in time. | UR-08 | Only registered students can be checked in. |
| FR-16 | The system shall store check-ins made without a network connection on the device and send them to the server when the connection returns, rejecting a conflicting check-in with a stated reason. | UR-08 | Offline check-ins must sync without duplication. |
| FR-17 | The system shall produce a monthly report per club with the number of events, registrations, check-ins and no-shows. | UR-10 | Reports are generated monthly for each club. |
| NFR-01 | The event list shall load in under 2 s for 95 % of requests *(draft measure)*. | UR-01 | Event lists must meet the response-time target. |
| NFR-02 | 4 of 5 first-time students register for an event in under 60 s without help *(draft measure)*. | UR-02 | Students must register easily within the time limit. |
| NFR-03 | After a network outage of 5 minutes, every check-in made offline shall reach the server once the connection returns *(Lab-02: check the measure)*. | UR-08 | Offline check-ins must sync after network recovery. |
| NFR-04 | Only the organiser of an event and administrators shall be able to see the personal data of the students registered for it. | UR-11 | Student data is restricted to organisers and administrators.|
| NFR-05 | The application shall work in the current and previous major version of Chrome, Edge, Safari and Firefox on phones and laptops. | UR-12 | The application must support the specified browsers. |
| NFR-06 | The phone number of a student shall be visible only to the organiser of the event the student registered for and to administrators (Lab-03 phone). | UR-11 | Phone numbers are restricted to organisers and administrators. |
| NFR-07 | The phone number of a student shall be deleted 30 days after the event (Lab-03 phone). | UR-11 | Phone numbers must be deleted after 30 days. |
| NFR-08 | TODO: one NFR for each Lab-02 quality attribute scenario S1 to S6, keeping its measure (Lab-02 S1 ... S6). | UR-?? | Each quality scenario must have a measurable requirement |
| NFR-09 | TODO: one privacy NFR for each remaining personal data field in the Lab-03 data inventory: who may see it and how long it is kept (Lab-03 <field>). | UR-11 | Each personal data field must have access and retention rules. |

## 3. Rejected or deferred needs
| Need | Reason |
|------|--------|
| Online payments | Out of scope for release 1; the first events are free. |
| Chat between students | Deferred; e-mail and in-app notifications (FR-10) cover the contact need for now. |
| Room booking | Out of scope for release 1; rooms are booked outside Club Hub. |
| TODO: other out-of-scope needs from your list | Add every need you do not turn into a UR, with a one-line reason. |
