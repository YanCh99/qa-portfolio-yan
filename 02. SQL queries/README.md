# SQL queries

[Admissions](admissions.sql) · [Quiz results](quiz-results.sql) · [Original exercises](../yan_chirv_SQL)

## Admissions

The MySQL exercise builds an applicant table from exam scores, excludes applicants below a program’s subject minimum and adds achievement bonuses. Run it once in a disposable copy of the course database. The script creates and modifies the applicant table.

Check a score exactly at the minimum and one point below it. A candidate applying to two programs may qualify for only one. Compare totals before and after the bonus update for an applicant with no achievements.

## Quiz results

The report counts submitted answers and calculates the percentage correct. Two correct answers in three attempts should yield 66.67%. The original query groups by a shortened question label, so questions with matching prefixes can share a row. Group by question ID when distinct questions must stay separate.

Both exercises depend on the corresponding course schema.
