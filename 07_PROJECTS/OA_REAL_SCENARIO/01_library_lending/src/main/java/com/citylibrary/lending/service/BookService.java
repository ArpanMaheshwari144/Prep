package com.citylibrary.lending.service;

import com.citylibrary.lending.dto.BookResponse;
import com.citylibrary.lending.dto.CreateBookRequest;
import com.citylibrary.lending.entity.Author;
import com.citylibrary.lending.entity.Book;
import com.citylibrary.lending.exception.BusinessRuleException;
import com.citylibrary.lending.exception.ResourceNotFoundException;
import com.citylibrary.lending.mapper.BookMapper;
import com.citylibrary.lending.repository.AuthorRepository;
import com.citylibrary.lending.repository.BookRepository;
import java.util.List;
import org.springframework.stereotype.Service;
import org.springframework.transaction.annotation.Transactional;

@Service
@Transactional(readOnly = true)
public class BookService {

    private final BookRepository bookRepository;
    private final AuthorRepository authorRepository;
    private final BookMapper bookMapper;

    public BookService(BookRepository bookRepository, AuthorRepository authorRepository, BookMapper bookMapper) {
        this.bookRepository = bookRepository;
        this.authorRepository = authorRepository;
        this.bookMapper = bookMapper;
    }

    public List<BookResponse> searchByTitle(String title) {
        return bookRepository.findByTitleContainingIgnoreCaseOrderByTitleAsc(title).stream()
                .map(bookMapper::toResponse)
                .toList();
    }

    public BookResponse getBook(Long id) {
        return bookRepository.findById(id)
                .map(bookMapper::toResponse)
                .orElseThrow(() -> new ResourceNotFoundException("Book", id));
    }

    @Transactional
    public BookResponse addBook(CreateBookRequest request) {
        if (bookRepository.existsByIsbn(request.isbn())) {
            throw new BusinessRuleException("A book with ISBN " + request.isbn() + " already exists");
        }
        Author author = findOrCreateAuthor(request.authorName().trim());
        Book book = bookRepository.save(bookMapper.toEntity(request, author));
        return bookMapper.toResponse(book);
    }

    private Author findOrCreateAuthor(String name) {
        return authorRepository.findByNameIgnoreCase(name)
                .orElseGet(() -> authorRepository.save(new Author(name)));
    }
}
