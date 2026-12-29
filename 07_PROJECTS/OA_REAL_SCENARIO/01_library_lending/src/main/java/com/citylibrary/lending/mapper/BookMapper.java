package com.citylibrary.lending.mapper;

import com.citylibrary.lending.dto.BookResponse;
import com.citylibrary.lending.dto.CreateBookRequest;
import com.citylibrary.lending.entity.Author;
import com.citylibrary.lending.entity.Book;
import org.springframework.stereotype.Component;

@Component
public class BookMapper {

    public Book toEntity(CreateBookRequest request, Author author) {
        return new Book(request.isbn(), request.title().trim(), author, request.totalCopies());
    }

    public BookResponse toResponse(Book book) {
        return new BookResponse(
                book.getId(),
                book.getIsbn(),
                book.getTitle(),
                book.getAuthor().getName(),
                book.getTotalCopies(),
                book.getAvailableCopies());
    }
}
