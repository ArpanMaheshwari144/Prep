package com.citylibrary.lending;

import static org.assertj.core.api.Assertions.assertThat;
import static org.assertj.core.api.Assertions.assertThatThrownBy;

import com.citylibrary.lending.dto.CreateLoanRequest;
import com.citylibrary.lending.dto.LoanResponse;
import com.citylibrary.lending.entity.Book;
import com.citylibrary.lending.entity.Loan;
import com.citylibrary.lending.entity.Member;
import com.citylibrary.lending.exception.BusinessRuleException;
import com.citylibrary.lending.service.LoanService;
import org.junit.jupiter.api.DisplayName;
import org.junit.jupiter.api.Test;
import org.springframework.beans.factory.annotation.Autowired;

class LoanServiceTest extends IntegrationTestBase {

    @Autowired
    private LoanService loanService;

    @Test
    @DisplayName("A loan without loanDays is due after 14 days")
    void usesDefaultLoanPeriod() {
        Book book = givenBook("Refactoring", 1);
        Member member = givenMember("Asha Rao");

        LoanResponse loan = loanService.borrowBook(
                new CreateLoanRequest(book.getId(), member.getId(), "Central", null));

        assertThat(loan.borrowedOn()).as("borrowedOn").isEqualTo(TODAY);
        assertThat(loan.dueOn()).as("dueOn").isEqualTo(TODAY.plusDays(14));
    }

    @Test
    @DisplayName("Returning a book closes the loan and puts the copy back, once")
    void returnsBook() {
        Loan loan = givenOpenLoan(givenMember("Asha Rao"), TODAY.plusDays(3));

        LoanResponse returned = loanService.returnBook(loan.getId());

        assertThat(returned.returnedOn()).as("returnedOn").isEqualTo(TODAY);
        assertThat(bookRepository.findById(loan.getBook().getId()).orElseThrow().getAvailableCopies())
                .as("available copies after the return").isEqualTo(2);
        assertThatThrownBy(() -> loanService.returnBook(loan.getId()))
                .isInstanceOf(BusinessRuleException.class)
                .hasMessageContaining("already been returned");
    }
}
