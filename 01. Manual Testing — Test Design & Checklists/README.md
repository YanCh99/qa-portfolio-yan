# Manual Testing — Test Design & Checklists

The checklist covers data sent to a credit bureau. It follows loans through changes in status and checks how the reporting rules affect the outgoing data.

## Test design

| Risk | Test data | Expected check |
| --- | --- | --- |
| A status maps to the wrong report value | Compare active and completed loans | Match each outgoing status to its source record and the mapping rules. |
| A date rule takes effect too early or too late | Use records immediately before, on and after 1 October 2022 | Verify which reporting rules apply on each date. |
| An optional field is populated incorrectly | Compare a missing value with a populated value | Check whether the field is omitted or sent according to the specification. |

## Execution evidence

The [original checklist](../qa-checklists.md) includes setup notes, field-level checks and execution comments in Russian. The table above summarizes test design and suggested boundary checks.
