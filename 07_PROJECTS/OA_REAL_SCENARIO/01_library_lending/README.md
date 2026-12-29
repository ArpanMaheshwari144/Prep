# City Library: Lending Service

> Original practice exercise written for interview preparation. It is not taken from any real assessment.

A small Spring Boot backend for a public library. Staff add books, register members, lend books and take them back.
Data lives in an in-memory H2 database and is reset on every start.

**Stack:** Java 17, Spring Boot 3.1, Spring Web, Spring Data JPA, Bean Validation, H2, JUnit 5.

## The issue

> **Borrowing a book does not work properly**
>
> Reported by the front desk:
>
> - "Members tell us where they want to collect the book, but the loan never shows the branch."
> - "We lent out our only copy of a book and the catalogue still says it is available. Then the system let us lend it to somebody else as well."
> - "One of our long-time regulars is refused every time with *Member has an overdue loan*. I checked, she has brought everything back."
>
> Adding books, searching the catalogue and registering members all work fine.

**Your task:** find the causes in the code and fix them so that the API behaves as described below.
Some tests currently fail. When you are done, every test should pass.

- Do not change the tests, the URLs or the JSON field names.
- You do not need to add dependencies.
- Two people borrowing the same last copy at the same instant is out of scope.

Suggested time: 30 to 60 minutes.

## Required behaviour

All dates are ISO dates (`yyyy-MM-dd`). "Today" is the server's current date.

### `POST /api/loans`: borrow a book

Request:

```json
{
  "bookId": 1,
  "memberId": 2,
  "pickupBranch": "Riverside",
  "loanDays": 7
}
```

| Field | Rules |
|---|---|
| `bookId` | required |
| `memberId` | required |
| `pickupBranch` | required, not blank, at most 40 characters |
| `loanDays` | optional, 1 to 30, default 14 |

Success: **201 Created**. The loan is stored, and the book's `availableCopies` goes down by one.

```json
{
  "id": 3,
  "bookId": 1,
  "bookTitle": "Effective Java",
  "memberId": 2,
  "memberName": "Daniel Kim",
  "pickupBranch": "Riverside",
  "borrowedOn": "2024-03-15",
  "dueOn": "2024-03-22",
  "returnedOn": null
}
```

`borrowedOn` is today, `dueOn` is `borrowedOn` plus `loanDays`, and `pickupBranch` is the value from the request.

Errors (nothing is stored and `availableCopies` does not change). They are checked in this order:

| Case | Status | `message` |
|---|---|---|
| Body is missing or is not valid JSON | 400 | `Request body is missing or malformed` |
| A field breaks a rule above | 400 | `Validation failed` |
| Book does not exist | 404 | `Book 99 was not found` |
| Member does not exist | 404 | `Member 99 was not found` |
| Membership is suspended | 409 | `Membership is suspended` |
| Member has an overdue loan | 409 | `Member has an overdue loan` |
| Member already has 3 active loans | 409 | `Member already has the maximum of 3 active loans` |
| No copy is available | 409 | `No copies of 'Effective Java' are available` |

Definitions:

- A loan is **active** while the book has not been returned. A member may have up to 3 active loans, so the third is allowed and the fourth is refused.
- A loan is **overdue** when it is active and its `dueOn` is before today. A loan due today is not overdue.
- Loans that have been returned, even if they were returned late, never stop a member from borrowing.

Every error has the same shape. `fieldErrors` has one entry per invalid field, and is empty for other errors:

```json
{
  "status": 400,
  "message": "Validation failed",
  "fieldErrors": { "pickupBranch": "must not be blank" }
}
```

### `GET /api/members/{id}/loans`: loans of a member

**200 OK** with an array of loans in the same format as above, newest first. With `?activeOnly=true`, only active loans are listed.
**404** if the member does not exist.

### `GET /api/books/{id}`: one book

**200 OK**, or **404** if the book does not exist. `availableCopies` is `totalCopies` minus the number of active loans of that book.

```json
{
  "id": 1,
  "isbn": "9780134685991",
  "title": "Effective Java",
  "authorName": "Joshua Bloch",
  "totalCopies": 3,
  "availableCopies": 2
}
```

### Other endpoints

| Endpoint | Purpose |
|---|---|
| `GET /api/books?title=java` | search the catalogue |
| `POST /api/books` | add a book |
| `GET /api/members/{id}` | one member |
| `POST /api/members` | register a member |
| `POST /api/loans/{id}/return` | return a book |

## Running

You need Java 17 and Maven. Run these from the project folder.

```
mvn test                         run all tests
mvn test -Dtest=LoanApiTest      run one test class
mvn spring-boot:run              start the app on http://localhost:8080
```

Sample data at start: books 1 to 3 (Effective Java, Refactoring, Malgudi Days) and members 1 to 3
(Asha Rao, Daniel Kim, and Priya Nair, who is suspended). Asha has two old loans, both returned.

Try it (Git Bash, macOS or Linux):

```
curl -i -X POST http://localhost:8080/api/loans \
  -H "Content-Type: application/json" \
  -d '{"bookId": 1, "memberId": 2, "pickupBranch": "Riverside", "loanDays": 7}'
```

PowerShell:

```
Invoke-RestMethod -Method Post -Uri http://localhost:8080/api/loans -ContentType "application/json" `
  -Body '{"bookId": 1, "memberId": 2, "pickupBranch": "Riverside", "loanDays": 7}'
```
