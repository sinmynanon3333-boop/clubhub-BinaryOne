# Prototype Usability Validation Report · Lab-05 Challenge

**Target Feature:** Student Event Registration & Cancellation Flow\
**Prototype Path:** [`prototype/index.html`](./prototype/index.html)\
**Date:** 2026-12-11\
**Evaluators:** Team counterBlock

> **Evaluation status:** This report is a simulated usability evaluation
> draft. The participants and observations below were supplied or
> proposed for drafting purposes; they must not be presented as results
> of real testing unless the participants actually complete the tasks
> and provide the recorded feedback.

------------------------------------------------------------------------

## 1. Evaluation Protocol

A simulated Think-Aloud usability evaluation was prepared for the
Student Event Registration & Cancellation flow of ITC Club Hub.

### Participants

   Participant  Name          University   Major    Year
  ------------- ------------- ------------ ------- ------
        1       Seng Sombat   RUPP         ITE       2
        2       Lay Jammy     RUPP         ITE       2

### Usability Tasks

1.  **Task 1 (Event Discovery & Registration):** Find an upcoming event
    and register for it.
2.  **Task 2 (Registration Confirmation):** Find the registered event
    and view its ticket or confirmation details.

**Scope note:** Although the target feature includes both registration
and cancellation, the two selected tasks evaluate event discovery,
registration, and confirmation only. Cancellation was not evaluated in
this session, so this report does not make claims about the usability of
the cancellation flow or the 24-hour cancellation rule.

------------------------------------------------------------------------

## 2. Think-Aloud Observations & Findings

The following observations are **hypothetical examples** prepared to
demonstrate how findings could be documented. They are not verified
participant statements or results from an actual usability session.

  -----------------------------------------------------------------------------------
       ID       Participant   Task       Simulated         Severity    Category
                                         Observation                   
  ------------- ------------- ---------- --------------- ------------- --------------
   **OBS-01**   Seng Sombat   Task 1     The participant    Medium     Feedback &
                                         finds an                      System Status
                                         upcoming event                
                                         and completes                 
                                         registration,                 
                                         but is unsure                 
                                         whether the                   
                                         registration                  
                                         was successful.               

   **OBS-02**   Lay Jammy     Task 1     The participant      Low      Usability
                                         completes                     Enhancement
                                         registration                  
                                         and suggests                  
                                         showing a                     
                                         clearer success               
                                         message after                 
                                         selecting the                 
                                         Register                      
                                         button.                       

   **OBS-03**   Seng Sombat   Task 2     The participant    Medium     Navigation &
                                         locates the                   Information
                                         registered                    Architecture
                                         event but would               
                                         prefer the                    
                                         ticket or                     
                                         confirmation                  
                                         details to be                 
                                         easier to                     
                                         access.                       

   **OBS-04**   Lay Jammy     Task 2     The participant      Low      Visual
                                         finds the                     Hierarchy
                                         confirmation                  
                                         details and                   
                                         suggests making               
                                         the event date,               
                                         time, and                     
                                         location more                 
                                         noticeable.                   
  -----------------------------------------------------------------------------------

------------------------------------------------------------------------

## 3. Findings Synthesis & Actionable Decisions

Based on the simulated observations, the following improvements are
proposed for consideration:

1.  **Improve registration feedback (OBS-01 and OBS-02):** Display a
    clear success message after a registration is completed. The message
    should make it obvious that the student's registration has been
    recorded.
2.  **Improve access to confirmation details (OBS-03):** Make the
    registered event and its ticket or confirmation information easy to
    locate from the student's event or registration area.
3.  **Improve confirmation readability (OBS-04):** Give the event date,
    time, and location clear visual emphasis on the confirmation screen.
4.  **Cancellation flow remains unvalidated:** The selected tasks did
    not include cancellation. A separate usability test should ask
    participants to locate a registration and cancel it before the
    24-hour cutoff. The team should then verify whether the deadline and
    cancellation outcome are understandable.

### Proposed Follow-up Actions

-   [ ] Add a clear registration-success message.
-   [ ] Review the navigation to registered events and confirmation
    details.
-   [ ] Improve the visual hierarchy of event date, time, and location.
-   [ ] Prepare a separate usability task for registration cancellation.
-   [ ] Conduct the evaluation with the named participants and replace
    simulated observations with their actual feedback.

------------------------------------------------------------------------

## 4. Evaluation Limitations

This document is a simulated report draft, not evidence that usability
testing has taken place. The observations, severity ratings, and
categories are illustrative. Before submitting it as a completed
usability validation report, the team should conduct the tasks with the
participants, record their actual comments and difficulties, and revise
this report accordingly.

The current evaluation covers only event discovery, registration, and
registration confirmation. It does not validate event cancellation, the
24-hour cancellation deadline, or any other untested functionality.
