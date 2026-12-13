# UC-02 · Register for an event

* **Primary actor:** Student
* **Level:** User goal
* **Stakeholders and interests:**
  * **Student:** Wants to browse upcoming events, reserve a seat quickly, and receive clear confirmation, waiting-list options, or error feedback.
  * **Club Leader:** Wants room capacity enforced fairly and reliable attendance commitments for club events.
  * **Organiser:** Wants an accurate, duplicate-free registration list ready for reminders and door check-in.
  * **Admin:** Wants all registrations tied to valid student IDs for accurate campus-wide engagement reporting.
* **Precondition:** The student is identified with a valid student ID, and at least one published event exists in the system.
* **Trigger:** The student browses available events, selects a target event, and requests to register.

## Main success scenario
1. Student browses upcoming published events, selects an event, and submits their student ID to register.
2. System checks the event's active registration count against its maximum capacity and confirms that at least one seat is available.
3. System checks existing registrations for the event and confirms that the student is not already registered.
4. System verifies that the event's scheduled start date and time are in the future relative to the current system clock.
5. System records a new Registration linking the student ID and event ID with status "Registered" and a creation timestamp.
6. System increments the event's active registration count by 1 and recalculates the remaining available seats.
7. System displays a seat confirmation message containing the event details and the updated remaining seat count.

## Alternative flows
* **2a. Event is already full:**
  1. System detects that the event's active registration count equals its maximum capacity.
  2. System declines standard seat reservation and prompts the student: "Event is full. Would you like to join the waiting list?".
  3. If the student accepts, the system adds the student to the event waiting list and displays their queue position; otherwise, the use case ends without creating a record.

* **3a. Student already registered:**
  1. System finds an existing Registration record for the same student ID and event ID with status "Registered".
  2. System rejects the request and displays a duplicate warning: "Duplicate registration: Student is already registered for this event".
  3. Use case terminates without modifying the event's registration count.

* **4a. Event date in past:**
  1. System detects that the event's start date and time are earlier than or equal to the current system time.
  2. System rejects the registration request and displays: "Cannot register for an event in the past".
  3. Use case terminates without creating a Registration record.

## Postcondition
* **Success:** A new Registration record with status "Registered" is stored for the student and event, and the event's remaining seat count is reduced by 1.
* **Alternative flows (2a, 3a, 4a):** No confirmed seat is assigned and the active registration count remains unchanged (under 2a, the student may optionally be stored on the waiting list).

## FLow Diagram

```mermaid
flowchart TD
    A(["Student browses events, selects event & submits Student ID"]) --> B{"Is the event full?"}
    B -- "Yes (2a)" --> C["Prompt: Event is full. Join waiting list?"]
    C -- "Yes" --> D["Add student to Waiting List & show queue position"]
    C -- "No" --> Z(["End: Registration Not Completed"])
    D --> Z

    B -- "No" --> E{"Is the student already registered?"}
    E -- "Yes (3a)" --> F["Display warning: Student is already registered"]
    F --> Z

    E -- "No" --> G{"Is the event date in the future?"}
    G -- "No (4a: Past date)" --> H["Display: Cannot register for an event in the past"]
    H --> Z

    G -- "Yes" --> I["Create Registration record with status Registered"]
    I --> J["Increment registered count & update remaining seats"]
    J --> K["Display seat confirmation message"]
    K --> Y(["End: Seat Confirmed"])
```