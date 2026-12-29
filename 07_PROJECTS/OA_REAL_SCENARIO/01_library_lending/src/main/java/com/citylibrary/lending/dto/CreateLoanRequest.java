package com.citylibrary.lending.dto;

import jakarta.validation.constraints.Max;
import jakarta.validation.constraints.Min;
import jakarta.validation.constraints.NotBlank;
import jakarta.validation.constraints.NotNull;
import jakarta.validation.constraints.Size;

public record CreateLoanRequest(
        @NotNull Long bookId,
        @NotNull Long memberId,
        @NotBlank @Size(max = 40) String pickupBranch,
        @Min(1) @Max(30) Integer loanDays) {
}
