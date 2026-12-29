package com.citylibrary.lending.dto;

import jakarta.validation.constraints.Min;
import jakarta.validation.constraints.NotBlank;
import jakarta.validation.constraints.NotNull;
import jakarta.validation.constraints.Pattern;
import jakarta.validation.constraints.Size;

public record CreateBookRequest(
        @NotBlank @Pattern(regexp = "\\d{13}", message = "must be 13 digits") String isbn,
        @NotBlank @Size(max = 200) String title,
        @NotBlank @Size(max = 120) String authorName,
        @NotNull @Min(1) Integer totalCopies) {
}
