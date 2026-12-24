# Architectural Evolution Notes (Lab-06 · Challenge)

## 1. What Future SE Courses Add Later
- **Web & Mobile Front-End Layer:** Replace or sit alongside `clubhub-cli` with an HTTP/REST API (or web SPA + mobile client) for students, organisers, and administrators.
- **Database Storage (`clubhub_db`):** Replace CSV file storage (`events.csv`, `registrations.csv`) with a relational database (e.g. PostgreSQL or SQLite) for concurrent multi-user access.
- **Authentication & Authorization:** Integrate ITC Student SSO / directory verification so student identity is authenticated before calling `RegistrationService` or `ReportService`.
- **External Notification Adapter:** Add a concrete email/SMS adapter for reminders (`Email Service` from Task 1).

## 2. Which Components Survive Unchanged
- **`clubhub_core` (Domain Entities, Business Rules, Services, and Repository Interfaces):**
  Survives **unchanged** because it depends only on abstract interfaces (`EventRepository`, `RegistrationRepository`) rather than CSV files or console I/O (Dependency Inversion Principle).
  - Domain classes (`Club`, `Event`, `Student`, `Registration`), state machine rules (`registration_rules`), and policies (`CancellationPolicy`) stay intact.
  - Only the outer adapters (`clubhub-cli` → web API, `clubhub_storage` CSV → SQL database) are swapped or added around `clubhub_core`.