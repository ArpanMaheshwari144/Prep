package com.citylibrary.lending;

import static org.assertj.core.api.Assertions.assertThat;
import static org.hamcrest.Matchers.hasSize;
import static org.springframework.test.web.servlet.request.MockMvcRequestBuilders.get;
import static org.springframework.test.web.servlet.request.MockMvcRequestBuilders.post;
import static org.springframework.test.web.servlet.result.MockMvcResultMatchers.jsonPath;
import static org.springframework.test.web.servlet.result.MockMvcResultMatchers.status;

import com.citylibrary.lending.entity.Book;
import com.citylibrary.lending.entity.Member;
import org.junit.jupiter.api.DisplayName;
import org.junit.jupiter.api.Test;
import org.springframework.http.MediaType;
import org.springframework.test.web.servlet.ResultActions;

class LoanApiTest extends IntegrationTestBase {

    @Test
    @DisplayName("POST /api/loans creates a loan with the requested period")
    void createsLoan() throws Exception {
        Book book = givenBook("Clean Code", 2);
        Member member = givenMember("Asha Rao");

        mockMvc.perform(post("/api/loans").contentType(MediaType.APPLICATION_JSON).content("""
                        {"bookId": %d, "memberId": %d, "pickupBranch": "Riverside", "loanDays": 7}
                        """.formatted(book.getId(), member.getId())))
                .andExpect(status().isCreated())
                .andExpect(jsonPath("$.id").isNumber())
                .andExpect(jsonPath("$.bookId").value(book.getId()))
                .andExpect(jsonPath("$.bookTitle").value("Clean Code"))
                .andExpect(jsonPath("$.memberId").value(member.getId()))
                .andExpect(jsonPath("$.memberName").value("Asha Rao"))
                .andExpect(jsonPath("$.borrowedOn").value("2024-03-15"))
                .andExpect(jsonPath("$.dueOn").value("2024-03-22"))
                .andExpect(jsonPath("$.returnedOn").isEmpty());
    }

    @Test
    @DisplayName("POST /api/loans returns the pickup branch that was requested")
    void returnsPickupBranch() throws Exception {
        Book book = givenBook("Clean Code", 2);
        Member member = givenMember("Asha Rao");

        borrow(book, member)
                .andExpect(status().isCreated())
                .andExpect(jsonPath("$.pickupBranch").value("Riverside"));
    }

    @Test
    @DisplayName("GET /api/members/{id}/loans lists a new loan with its details")
    void newLoanIsListedForMember() throws Exception {
        Book book = givenBook("Clean Code", 2);
        Member member = givenMember("Asha Rao");
        borrow(book, member).andExpect(status().isCreated());

        mockMvc.perform(get("/api/members/{id}/loans", member.getId()).param("activeOnly", "true"))
                .andExpect(status().isOk())
                .andExpect(jsonPath("$", hasSize(1)))
                .andExpect(jsonPath("$[0].bookTitle").value("Clean Code"))
                .andExpect(jsonPath("$[0].dueOn").value("2024-03-29"))
                .andExpect(jsonPath("$[0].pickupBranch").value("Riverside"));
    }

    @Test
    @DisplayName("GET /api/books/{id} shows one copy fewer after a loan")
    void borrowingReducesAvailableCopies() throws Exception {
        Book book = givenBook("Clean Code", 3);
        borrow(book, givenMember("Asha Rao")).andExpect(status().isCreated());

        mockMvc.perform(get("/api/books/{id}", book.getId()))
                .andExpect(status().isOk())
                .andExpect(jsonPath("$.totalCopies").value(3))
                .andExpect(jsonPath("$.availableCopies").value(2));
    }

    @Test
    @DisplayName("POST /api/loans returns 409 once the last copy is out")
    void lastCopyCannotBeBorrowedTwice() throws Exception {
        Book book = givenBook("Clean Code", 1);
        borrow(book, givenMember("Asha Rao")).andExpect(status().isCreated());

        borrow(book, givenMember("Daniel Kim"))
                .andExpect(status().isConflict())
                .andExpect(jsonPath("$.message").value("No copies of 'Clean Code' are available"));
    }

    @Test
    @DisplayName("POST /api/loans accepts a member whose earlier loans are all returned")
    void memberWithReturnedLoansCanBorrow() throws Exception {
        Book book = givenBook("Clean Code", 2);
        Member member = givenMember("Asha Rao");
        givenReturnedLoan(member, TODAY.minusDays(40), TODAY.minusDays(45));
        givenReturnedLoan(member, TODAY.minusDays(20), TODAY.minusDays(18));

        borrow(book, member).andExpect(status().isCreated());
    }

    @Test
    @DisplayName("POST /api/loans returns 409 when the member has an overdue loan")
    void memberWithOverdueLoanIsRejected() throws Exception {
        Book book = givenBook("Clean Code", 2);
        Member member = givenMember("Asha Rao");
        givenOpenLoan(member, TODAY.minusDays(1));

        borrow(book, member)
                .andExpect(status().isConflict())
                .andExpect(jsonPath("$.message").value("Member has an overdue loan"));
        assertThat(loanRepository.count()).as("number of loans stored").isEqualTo(1);
    }

    @Test
    @DisplayName("POST /api/loans accepts a member whose open loan is due today")
    void loanDueTodayIsNotOverdue() throws Exception {
        Book book = givenBook("Clean Code", 2);
        Member member = givenMember("Asha Rao");
        givenOpenLoan(member, TODAY);

        borrow(book, member).andExpect(status().isCreated());
    }

    @Test
    @DisplayName("POST /api/loans allows a third active loan and rejects a fourth with 409")
    void activeLoanLimitIsThree() throws Exception {
        Member member = givenMember("Asha Rao");
        givenOpenLoan(member, TODAY.plusDays(5));
        givenOpenLoan(member, TODAY.plusDays(6));

        borrow(givenBook("Third Book", 2), member).andExpect(status().isCreated());
        borrow(givenBook("Fourth Book", 2), member)
                .andExpect(status().isConflict())
                .andExpect(jsonPath("$.message").value("Member already has the maximum of 3 active loans"));
    }

    @Test
    @DisplayName("POST /api/loans returns 400 with one message per invalid field")
    void invalidRequestIsRejected() throws Exception {
        mockMvc.perform(post("/api/loans").contentType(MediaType.APPLICATION_JSON).content("""
                        {"pickupBranch": " ", "loanDays": 31}
                        """))
                .andExpect(status().isBadRequest())
                .andExpect(jsonPath("$.message").value("Validation failed"))
                .andExpect(jsonPath("$.fieldErrors.bookId").exists())
                .andExpect(jsonPath("$.fieldErrors.memberId").exists())
                .andExpect(jsonPath("$.fieldErrors.pickupBranch").exists())
                .andExpect(jsonPath("$.fieldErrors.loanDays").exists());
    }

    @Test
    @DisplayName("POST /api/loans returns 404 for an unknown book")
    void unknownBookIsNotFound() throws Exception {
        Member member = givenMember("Asha Rao");

        mockMvc.perform(post("/api/loans").contentType(MediaType.APPLICATION_JSON).content("""
                        {"bookId": 999999, "memberId": %d, "pickupBranch": "Riverside"}
                        """.formatted(member.getId())))
                .andExpect(status().isNotFound())
                .andExpect(jsonPath("$.message").value("Book 999999 was not found"));
    }

    private ResultActions borrow(Book book, Member member) throws Exception {
        return mockMvc.perform(post("/api/loans").contentType(MediaType.APPLICATION_JSON).content("""
                {"bookId": %d, "memberId": %d, "pickupBranch": "Riverside"}
                """.formatted(book.getId(), member.getId())));
    }
}
