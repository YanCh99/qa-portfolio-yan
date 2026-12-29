# Python Test Automation — UI & API Tests

## REST API

[API project and setup](https://github.com/YanCh99/api_tests_pet_project) · [Test cases](https://github.com/YanCh99/api_tests_pet_project/blob/main/api_tests/test_objects.py)

Nine pytest cases cover list and detail requests, a missing ID, parameterized creation, updates and deletion. Fixtures manage the HTTP session and clean up temporary objects.

## Selenium UI

Start with the [product tests](AQA/test_product_page.py). The guest test adds a product to the basket and checks its name and price. The [product page object](AQA/pages/product_page.py) implements the actions and assertions. [Locators](AQA/pages/locators.py) keep selectors in one place.

## Run the UI suite

Use Python 3.13 in a virtual environment. From this directory, install the dependencies and list the tests.

```bash
python -m pip install -r AQA/requirements.txt
python -m pytest AQA --collect-only -q
```

To run the tests, install Chrome and allow network access to the demo store. Some scenarios register test users.

```bash
python -m pytest AQA --language=en -v
```

The [browser fixture](AQA/conftest.py) opens a fresh Chrome session for each test.
