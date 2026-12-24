# Registration state table

| State \ Event | seatFreed  | cancel                             | checkIn   |
|---------------|------------|------------------------------------|-----------|
| Registered    | illegal    | Cancelled [start - now >= 24 h]    | CheckedIn |
| Waitlisted    | Registered | Cancelled [start - now >= 24 h]    | illegal   |
| Cancelled     | illegal    | illegal                            | illegal   |
| CheckedIn     | illegal    | illegal                            | illegal   |
