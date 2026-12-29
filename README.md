# QA Engineering Portfolio

I test web applications through the UI, API and database. These examples show how I document expected behavior, design checks and automate them in Python.

| Area | Work sample |
| --- | --- |
| Manual testing | [Three checklist screenshots](qa-checklists.md) |
| SQL | [Admissions queries](yan_chirv_SQL) join applicants to programs, calculate scores and filter by subject requirements. |
| BDD | [CRM scenarios in Gherkin](Gherkin_Test_Cases_Automation) cover credit reports, debtor status changes and document removal. |
| Python UI automation | [Selenium and pytest](AQA) cover login navigation, basket contents and product pricing. |
| Python API automation | [HTTP client](https://github.com/YanCh99/api_tests_pet_project/blob/main/client/api_client.py) and [REST API practice examples](https://github.com/YanCh99/api_tests_pet_project/tree/main/practice) for reading, creating, updating and deleting objects. |
| Embedded systems | [Arduino. Smart Cage — Dumb Bird](Arduino.%20Smart%20Cage%20%E2%80%94%20Dumb%20Bird) · IR commands, servo control, EEPROM recovery and a bench test plan. |

## Follow a UI test

Start with the [product tests](AQA/test_product_page.py). The guest test adds a product to the basket and checks its name and price. The [product page object](AQA/pages/product_page.py) implements the actions and assertions. [Locators](AQA/pages/locators.py) keep selectors in one place.

## Run the UI suite

Use Python 3.13 in a virtual environment. From the repository root, install the dependencies and list the tests.

```bash
python -m pip install -r AQA/requirements.txt
python -m pytest AQA --collect-only -q
```

To run the tests, install Chrome and allow network access to the demo store. Some scenarios register test users.

```bash
python -m pytest AQA --language=en -v
```

The [browser fixture](AQA/conftest.py) opens a fresh Chrome session for each test.
