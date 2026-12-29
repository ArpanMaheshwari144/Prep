package com.citylibrary.lending.mapper;

import com.citylibrary.lending.dto.CreateLoanRequest;
import com.citylibrary.lending.dto.LoanResponse;
import com.citylibrary.lending.entity.Book;
import com.citylibrary.lending.entity.Loan;
import com.citylibrary.lending.entity.Member;
import java.time.LocalDate;
import org.springframework.stereotype.Component;

@Component
public class LoanMapper {

    public Loan toEntity(CreateLoanRequest request, Book book, Member member,
                         LocalDate borrowedOn, int defaultPeriodDays) {
        int loanDays = request.loanDays() != null ? request.loanDays() : defaultPeriodDays;

        Loan loan = new Loan();
        loan.setBook(book);
        loan.setMember(member);
        loan.setBorrowedOn(borrowedOn);
        loan.setDueOn(borrowedOn.plusDays(loanDays));
        return loan;
    }

    public LoanResponse toResponse(Loan loan) {
        return new LoanResponse(
                loan.getId(),
                loan.getBook().getId(),
                loan.getBook().getTitle(),
                loan.getMember().getId(),
                loan.getMember().getFullName(),
                loan.getPickupBranch(),
                loan.getBorrowedOn(),
                loan.getDueOn(),
                loan.getReturnedOn());
    }
}
