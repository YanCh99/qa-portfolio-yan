# BDD — Gherkin Test Scenarios

[Read the feature file](crm.feature) · [Original cases and SQL checks](../Gherkin_Test_Cases_Automation)

The three scenario outlines cover nine examples. The original cases include the SQL used to select records and verify results. The feature file documents behavior and requires step definitions and a test CRM for execution.

| Workflow | Coverage | Verification |
| --- | --- | --- |
| Credit report | Administrator and Verifier | Compare the displayed monthly installment with the database. |
| Collections | Five target statuses | Check the success message and the latest stored status. |
| Identity scan | Administrator and Verifier | Verify that the selected file ID disappears. |

Use an isolated borrower record with a disposable scan and restore the initial collection status after each example.
