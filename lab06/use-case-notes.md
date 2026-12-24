# Lab-06 Use Case Notes — ITC Club Hub

## Relationships

- **«include» `Register for event` → `Identify student`:** Both `Register for event` (US-08) and `Check in student` (US-13) require verifying a student by their student ID (for example, `S2001`) before checking duplicates or recording attendance. Extracting `Identify student` keeps that shared validation step in one place so the base use case always executes it first.
- **«extend» `Join waiting list` → `Register for event`:** Standard registration (US-08) completes normally whenever seats remain open. Only when an event is already at full capacity (for example, `30/30` registered) does the student optionally choose to `Join waiting list` (US-09), making it a conditional extension of `Register for event`.

## Use case to story

| Use case | Actor(s) | Stories |
| :--- | :--- | :--- |
| Browse and filter events | Student | US-06, US-07 |
| Register for event | Student | US-08 |
| Join waiting list | Student | US-09 |
| View registered events | Student | US-10 |
| Cancel registration | Student | US-11 |
| Identify student | *(included by Register for event)* | US-08, US-13 |
| Register club | Club Leader | US-01 |
| Publish event | Club Leader | US-03 |
| Update or cancel event | Organiser, Club Leader | US-04, US-05 |
| Check in student | Organiser | US-13, US-14 |
| Export attendance roster | Organiser | US-15 |
| Send event reminders | Organiser, Email Service | US-12 |
| Approve or reject club | Administrator | US-02 |
| Generate campus reports | Administrator | US-16, US-17 |