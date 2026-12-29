package com.citylibrary.lending.dto;

import java.time.LocalDate;

public record LoanResponse(
        Long id,
        Long bookId,
        String bookTitle,
        Long memberId,
        String memberName,
        String pickupBranch,
        LocalDate borrowedOn,
        LocalDate dueOn,
        LocalDate returnedOn) {
}
