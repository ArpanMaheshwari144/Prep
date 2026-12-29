package com.citylibrary.lending.dto;

public record BookResponse(
        Long id,
        String isbn,
        String title,
        String authorName,
        int totalCopies,
        int availableCopies) {
}
