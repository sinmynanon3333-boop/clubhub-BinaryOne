# Conflicts · ITC Club Hub

## C1 · Phone number: mandatory or optional
- **Positions :**
   - *Organiser* : "Make the phone number mandatory, we must be able to call no-shows."  
   - *Student representative* (and Lab-03 data inventory): "The phone number stays optional; collect only what is needed."
- **Interests** : The organiser wants to reach every student who does not show up, to know who is still coming and to avoid wasted food and badges. The student representative wants to collect as little personal data as possible and to keep it private.
- **Options :** 
   - (a) phone number mandatory for everyone, with strict visibility and retention rules 
   - (b) no phone number at all, contact by e-mail only (c) phone number optional, with e-mail or in-app notification as the way to reach no-shows
- **Decision :** (a). The phone number is mandatory when a student registers for an event. Only the organiser of that event and administrators can see it, and it is deleted 30 days after the event.
- **Rationale :**  A phone call is the fastest way to reach a no-show, and with an optional number the organiser could not reach the students who are most likely to be missing. The phone number is therefore needed for a stated purpose (contacting no-shows). The risk to the Lab-03 principle of collecting only what is needed is reduced by showing the number only to the organiser of that event and by deleting it after 30 days. The client should confirm this trade-off.
- **Requirements created or changed :** 
   - FR-09 (Phone number is required)
   - FR-10 (Notifications only go to registered students) 
   - NFR-06 (Cancellation closes 24h before the event start) 
   - NFR-07 (Cancellation releases one event place)
   - UR-09 (Organiser can contact students that don't show up)
- **Agreed by :** Product Owner and Team members on 2026-11-03

## C2 · Cancellation deadline: until the event starts or 48 hours before
- **Positions :** 
   -*Club president* : "Let students cancel until the event starts; flexibility attracts people."  
   -*Organiser* : "Close cancellation 48 hours before; we order food and print badges two days ahead."
- **Interests :** The president wants students to feel safe signing up, because easy cancelling brings more registrations. The organiser needs a final head count at the moment food and badges are ordered.
- **Options :** 
  - (a) cancel any time until the event starts 
  - (b) cancel only until 48 hours before the event 
- **Decision :** (b). A student can cancel a registration only until 48 hours before the event start. After that the system rejects the cancellation and shows the deadline. When the deadline passes, the organiser sees the confirmed head count, and a place freed before the deadline is offered to the waiting list.
- **Rationale :** Easy cancelling encourages students to register, which is the goal of the club president. The organiser still gets the information needed to adjust food and badge orders, because late cancellations are flagged and the head count is always visible.
- **Requirements created or changed :** 
   - FR-05 (Cancellation close 24h before the event start) 
   - FR-06 (Cancellation close 24h before the event start)
   - FR-07 (Cancellation releases one event place)
   - FR-08 (Organisers can set shorter cancellation deadlines) 
   - FR-04 (changed: freed places go to the waiting list)
- **Agreed by :** Product Owner and Team members on 2026-11-03

## C3 · Event approval: every event or same-day publishing
- **Positions :** 
   -*Administrator* : "I want to approve every event before it becomes visible."
   -*Club leaders* : "We must be able to publish on the same day; approval takes a week."
- **Interests :** The administrator wants control over what the university shows, over room clashes and over budget. The club leaders want to react quickly, for example to announce an event the day it is decided.
- **Options :** 
   - (a) approval for every event before it is visible 
   - (b) no approval, administrator reviews events after publication
- **Decision :** 
   - (a). Every new event stays in Pending status and becomes visible to students only after an administrator approves it. The administrator is notified when an event is submitted, and can reject or unpublish any event.
- **Rationale :** Approving every event gives the administrator full control over room clashes, budget and content before students see anything, which avoids the cost of removing a wrong event after it was published. Notifying the administrator at once is how the system shortens the wait that the club leaders fear.
- **Requirements created :** 
   - FR-13 (Event publication depends on club trust and approval requirements) 
   - FR-14 (Only administrators can manage event approval) 
- **Agreed by :** Product Owner and Team members on 2026-11-03
