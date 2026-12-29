# Manual Testing — Test Design & Checklists

The checklist covers data sent to a credit bureau. It follows loans through changes in status and checks how the reporting rules affect the outgoing data.

## Test design

| Risk | Test data | Expected check |
| --- | --- | --- |
| A status maps to the wrong report value | Compare active and completed loans | Match each outgoing status to its source record and the mapping rules. |
| A date rule takes effect too early or too late | Use records immediately before, on and after 1 October 2022 | Verify which reporting rules apply on each date. |
| An optional field is populated incorrectly | Compare a missing value with a populated value | Check whether the field is omitted or sent according to the specification. |

## Original checklist screenshots

Select a screenshot to view it at full size. The original notes are in Russian.

### Reporting rules and test setup

[![Reporting rules and test setup](screenshots/reporting-setup.png)](screenshots/reporting-setup.png)

### Loan statuses and field checks

[![Loan statuses and field checks](screenshots/loan-status-checks.png)](screenshots/loan-status-checks.png)

### Execution results and comments

[![Execution results and comments](screenshots/execution-comments.png)](screenshots/execution-comments.png)

## Related CRM test cases

[Original Gherkin scenarios and SQL checks](../03.%20BDD%20%E2%80%94%20Gherkin%20Test%20Scenarios#original-test-cases)
