# Lab 05 — Prioritise, trace and record what changed

Team CounterBlock · ITC Club Hub

## Files in this lab

| File | Description |
|------|-------------|
| `lab05/backlog.csv` | Estimated and prioritised stories: MoSCoW, points, value, sprint, FR links and issue numbers. |
| `lab05/traceability.csv` | One row per FR and NFR of `srs.md` with stories, future test name and status. |
| `lab05/user-stories.md` | Updated stories: Priority and Size filled, SRS source IDs, new stories US-06 to US-15, offline check-in split. |
| `lab05/check_must_share.py` | Script that checks Must points are at most 60 % of Must + Should + Could. |
| `lab05/create_issues.py` | Script that creates the `story` and `must` labels and one GitHub issue per Must story. |
| `lab05/README.md` | This record of the lab. |

## Inputs reused

| File | Version / tag / commit |
|------|------------------------|
| `lab04/srs.md` | v0.1 (2026-10-12), commit `<hash>` |
| `lab04/user-stories.md` | before Lab-05 (Priority and Size TBD), commit `<hash>` |

## Estimation and prioritisation

Planning poker with 1, 2, 3, 5, 8, 13. The offline check-in story was first sized 13, so it was split into US-12 (queue) and US-13 (sync), 5 points each. No story is above 8.

## Must share calculation

| MoSCoW | Stories | Points |
|--------|---------|--------|
| Must | US-01, US-02, US-03, US-06, US-07, US-09, US-10, US-11 | 29 |
| Should | US-08, US-15 | 11 |
| Could | US-04, US-05, US-12, US-14 | 15 |
| Won't | US-13 | 5 (excluded) |

Must share = 29 / (29 + 11 + 15) = 29 / 55 = **52.7 %**, which is at most 60 %. Result of `python lab05/check_must_share.py`.

## Value vs effort (Must and Should)

x = points / 8 (largest story is US-08, 8 points), y = value / 5. Stories with identical coordinates share a label.

```mermaid
quadrantChart
    title Value vs effort (Must and Should stories)
    x-axis Low effort --> High effort
    y-axis Low value --> High value
    quadrant-1 Plan carefully
    quadrant-2 Do first
    quadrant-3 Fill in
    quadrant-4 Reconsider
    US-06: [0.25, 0.8]
    US-01 US-02 US-11: [0.375, 0.8]
    US-10 US-15: [0.375, 0.6]
    US-03 US-07: [0.625, 1]
    US-09: [0.625, 0.8]
    US-08: [1, 0.8]
```

Sprint order for the Must stories: highest value for the lowest effort first, kept consistent with dependencies (a club must exist and be approved before it can publish an event, and an event must exist before students register).

- **Sprint 1 (18 points):** US-03, US-07, US-01, US-02, US-06.
- **Sprint 2 (11 points):** US-09, US-11, US-10.
- **Sprint 3:** Should stories US-08 and US-15. Could and Won't stories have no sprint yet.

## Traceability gaps

Rows of `traceability.csv` marked `gap` (no story):

- NFR-U04 (descriptive errors and help text)
- NFR-R01, NFR-R02, NFR-R03 (file errors, persist before success, write failure)
- NFR-R04 (availability, analysis only)
- NFR-S01, NFR-S02, NFR-S03, NFR-S04 (data minimisation, access, contact visibility, log redaction)
- NFR-S06 (data-file protection)
- NFR-S08, NFR-S09 (retention after graduation, consent withdrawal)

These are cross-cutting qualities. Decision for Lab-06: cover them as acceptance criteria of the design or add technical stories.

Stories without an FR (they trace only to the in-scope list in SRS 1.2): US-01, US-02, US-04, US-05. Proposal: add club-management and event update/cancel FRs in the next SRS version.

## Points to confirm with the client

- `srs.md` marks FR-04 and FR-11 as Must; the backlog sets US-08 to Should, US-12 to Could and US-13 to Won't to keep Must at most 60 %. The SRS priorities need reconciling (SRS assumption 10).
- Cancellation at exactly the deadline is accepted (SRS assumption 7).

## Change log

| Date | Version | What changed | Who |
|------|---------|--------------|-----|
| 2026-12-11 | 1.0 | Created backlog and traceability matrix, estimated and prioritised stories, added US-06 to US-15, split offline check-in, created GitHub issues for Must stories. | CounterBlock |