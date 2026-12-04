# Interview Notes · ITC Club Hub
Date: 2026-12-04 · Duration: 20 minutes
Client: Club President & Event Organiser
Attendees: Sin Meynanon, Ngoun Taymeng, Ath Mengcheu, Soth Monyoudom, Tra Makhen
Duration: 20min

---

## Question 1: Last Event Walkthrough
> "Two weeks ago we hosted a 50-seat coding workshop in Building A. We shared a Google Form in Telegram, and 78 students signed up before we noticed. We had to manually message 28 students to tell them the room was full."

## Question 2 & 3: Discovery & Current Tools
> "Each club posts in its own Telegram channel or Facebook page. Students miss events because there is no single calendar. We collect sign-ups in Google Forms and tick names off on a printed spreadsheet at the door."

## Question 4 & 5: Failure Modes & Capacity Limits
> "Overbooking and duplicate submissions are our biggest headaches. Room A-105 only fits 50 people safely, so registration must lock automatically the moment the last seat is taken."

## Question 6: No-Shows & Cancellations
> "Roughly 25% of registered students never show up. There is no simple way for them to cancel so someone else can take their spot."

## Question 7 & 8: Check-in at the Door & Devices
> "Organisers use their personal phones or one laptop at the entrance. Right now we search names on paper, which creates a huge bottleneck five minutes before the session starts."

## Question 9: Reporting to University Administration
> "After every month, the Student Affairs Office asks for total attendance numbers per club. Compiling paper sheets into Excel takes our secretary several hours."

## Probing & Adjectives Turned into Measurable Numbers:
- **Probing on "Fast Check-in":**
  > *Interviewer:* "You said check-in must be fast. How many seconds per student is acceptable?"
  > *Client:* **It needs to be under 2 seconds per student.** If we scan a QR code, it should confirm immediately so a queue of 60 students clears in a couple of minutes."
- **Probing on Network Failure (Offline requirement):**
  > *Interviewer:* "What happens if the hall Wi-Fi drops during check-in?"
  > *Client:* **Check-in must keep working 100% offline** and sync automatically once the connection returns. We cannot freeze the queue waiting for Wi-Fi."
- **Probing on Cancellation Cutoff:**
  > *Interviewer:* "How many hours before an event should cancellations close?"
  > *Client:* **12 hours before the event starts** so organisers have time to finalise seating and materials."
- **Probing on Privacy:**
  > *Interviewer:* "What student personal data should club leaders never see?"
  > *Client:* **Organisers only need the student's name and student ID.** Personal phone numbers, home addresses, and grades must stay hidden, and clubs should not see other clubs' attendee lists."

## Wrap-up & Open Questions Sent to Client
1. *Open Question 1:* Should walk-in students who did not pre-register be allowed to check in if empty seats remain after the event starts?
   *Client Answer:* "Yes, walk-ins are allowed 10 minutes after the start time only if empty seats remain, and they must still be logged with their student ID."
2. *Open Question 2:* What is the official student ID format used for validation at ITC?
   *Client Answer:* "Standard ITC student IDs starting with `p` or `e` followed by 8 digits, e.g., `p20250042` or `e20220001`."