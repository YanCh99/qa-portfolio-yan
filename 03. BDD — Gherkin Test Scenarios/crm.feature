Feature: CRM loan and borrower records

  @smoke
  Scenario Outline: Display the monthly installment from the credit bureau report
    Given I am signed in as a <role>
    And a loan has an active or processing credit record with a bureau summary
    When I open the loan's credit bureau report and select solvency
    Then the monthly installment should match the summary for that credit ID

    Examples:
      | role          |
      | Administrator |
      | Verifier      |

  @smoke
  Scenario Outline: Update the collection status of a selected loan
    Given I am signed in as an Administrator
    And a test loan has collection status "SENT_TO_COURT"
    When I find the loan by ID and current status
    And I change the selected loan's status to "<status>"
    Then the CRM should confirm the change
    And the latest collection record for the loan should have status "<status>"

    Examples:
      | status             |
      | NEW                |
      | PRECOLLECT         |
      | SENT_TO_COLLECTION |
      | SENT_TO_COLLECTOR  |
      | DONE               |

  @smoke
  Scenario Outline: Remove an identity scan from a borrower record
    Given I am signed in as a <role>
    And a test borrower has a disposable identity scan with a known file ID
    When I open the scan from the borrower's profile
    And I delete the displayed document
    Then the borrower files table should contain no record for that file ID

    Examples:
      | role          |
      | Administrator |
      | Verifier      |
