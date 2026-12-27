# UML / C++ consistency

Source: `docs/diagrams/club-hub-domain-classes.puml` as supplied by the team.

The table below maps the specified UML domain model to the Task 3 headers. Checkmarks mean the *mapping exists in this supplied code*, not that the original repository has been built and tested.

| Diagram element | C++ location | Mapping |
|---|---|---|
| class Club | `include/clubhub/club.hpp` | ✓ |
| class Event | `include/clubhub/event.hpp` | ✓ |
| class Student | `include/clubhub/student.hpp` | ✓ |
| class Registration | `include/clubhub/registration.hpp` | ✓ |
| Club -id | `Club::id_` | ✓ |
| Club -name | `Club::name_` | ✓ |
| Club -status | `Club::status_` | ✓ |
| Club -description | `Club::description_` | ✓ |
| Event -id | `Event::id_` | ✓ |
| Event -title | `Event::title_` | ✓ |
| Event -start | `Event::start_` | ✓ |
| Event -capacity | `Event::capacity_` | ✓ |
| Event -location | `Event::location_` | ✓ |
| Event -description | `Event::description_` | ✓ |
| Student -studentId | `Student::studentId_` | ✓ |
| Student -name | `Student::name_` | ✓ |
| Student -email | `Student::email_` | ✓ |
| Student -phone | `Student::phone_` | ✓ |
| Registration -id | `Registration::id_` | ✓ |
| Registration -status | `Registration::status_` | ✓ |
| Registration -registeredAt | `Registration::registeredAt_` | ✓ |
| Club +publish() | `Club::publish()` | ✓ |
| Club +approve() | `Club::approve()` | ✓ |
| Event +isInPast() | `Event::isInPast()` | ✓ |
| Registration +cancel() | `Registration::cancel()` | ✓ |
| Registration +checkIn() | `Registration::checkIn()` | ✓ |
| ClubStatus::Pending | `enum class ClubStatus (Pending)` | ✓ |
| ClubStatus::Approved | `enum class ClubStatus (Approved)` | ✓ |
| ClubStatus::Rejected | `enum class ClubStatus (Rejected)` | ✓ |
| RegistrationStatus::Registered | `enum class RegistrationStatus (Registered)` | ✓ |
| RegistrationStatus::Cancelled | `enum class RegistrationStatus (Cancelled)` | ✓ |
| RegistrationStatus::CheckedIn | `enum class RegistrationStatus (CheckedIn)` | ✓ |
| RegistrationStatus::Waitlisted | `enum class RegistrationStatus (Waitlisted)` | ✓ |
| Club 1 *-- 0..* Event | `Club::events_ (std::vector<Event>)` | ✓ |
| Event 1 -- 0..* Registration | `Registration::eventId_ (int; many records in service)` | ✓ |
| Student 1 -- 0..* Registration | `Registration::studentId_ (std::string; many records in service)` | ✓ |
| Student phone [0..1] | `Student::phone_ (std::optional<std::string>)` | ✓ |
| Club ..> ClubStatus | `Club::status_` | ✓ |
| Registration ..> RegistrationStatus | `Registration::status_` | ✓ |

## Reverse check: code-only elements requiring diagram decision

| Code-only element | Action needed | Status |
|---|---|---|
| `Registration::eventId_`, `Registration::studentId_` | Association foreign keys mandated by brief; document as association implementation, not UML attributes | ✓ |
| `Student::remindByEmail_` and privacy/consent operations | Existing Lab 03 behaviour; add to UML or remove if strict exactness required | Open |
| `Student::id()` legacy alias | Existing API compatibility; document as code-only or add to UML | Open |
| `Event::hasStarted()` legacy alias | Existing API compatibility; document as code-only or add to UML | Open |
| Constructors, accessors, `RegistrationError`, helpers | Implementation/API additions; document or exclude from domain-level UML by explicit modelling policy | Open |
| `RegistrationService` | Existing service outside four-class domain diagram; keep separate from domain comparison | Open |

## UML editor C++ generator comparison (verification required)

1. **Association representation:** Inspect the actual exported skeleton. The brief anticipates pointers or collections of pointers, whereas the chapter mapping uses `int eventId_` and `std::string studentId_`. Do not claim the generator uses pointers without checking.
2. **Optional phone:** Inspect whether the exported skeleton omits `[0..1] phone` or uses a plain string. Our header uses `std::optional<std::string>`.

## Known conflicts to resolve

- Earlier Event code and CSV use string IDs; UML and Task 3 require integer IDs. Existing CSV fixtures may need migration.
- Earlier requirements mention a 48-hour default cancellation policy; Task 3 BR-03 and REQ-12 specify 24 hours. This implementation follows the latter.
- The exact UML/code 1:1 claim cannot be signed off until code-only rows are resolved, generator export is inspected, and the full original project passes a clean build and tests.
