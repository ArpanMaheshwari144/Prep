package com.citylibrary.lending;

import com.citylibrary.lending.entity.Author;
import com.citylibrary.lending.entity.Book;
import com.citylibrary.lending.entity.Loan;
import com.citylibrary.lending.entity.Member;
import com.citylibrary.lending.entity.MembershipStatus;
import com.citylibrary.lending.repository.AuthorRepository;
import com.citylibrary.lending.repository.BookRepository;
import com.citylibrary.lending.repository.LoanRepository;
import com.citylibrary.lending.repository.MemberRepository;
import java.time.Clock;
import java.time.LocalDate;
import java.time.ZoneOffset;
import org.junit.jupiter.api.BeforeEach;
import org.springframework.beans.factory.annotation.Autowired;
import org.springframework.boot.test.autoconfigure.web.servlet.AutoConfigureMockMvc;
import org.springframework.boot.test.context.SpringBootTest;
import org.springframework.boot.test.context.TestConfiguration;
import org.springframework.context.annotation.Bean;
import org.springframework.context.annotation.Import;
import org.springframework.context.annotation.Primary;
import org.springframework.test.context.ActiveProfiles;
import org.springframework.test.web.servlet.MockMvc;

@SpringBootTest
@AutoConfigureMockMvc
@ActiveProfiles("test")
@Import(IntegrationTestBase.FixedClockConfig.class)
abstract class IntegrationTestBase {

    static final LocalDate TODAY = LocalDate.of(2024, 3, 15);

    @Autowired
    MockMvc mockMvc;
    @Autowired
    AuthorRepository authorRepository;
    @Autowired
    BookRepository bookRepository;
    @Autowired
    MemberRepository memberRepository;
    @Autowired
    LoanRepository loanRepository;

    private int sequence;

    @BeforeEach
    void cleanDatabase() {
        loanRepository.deleteAll();
        bookRepository.deleteAll();
        memberRepository.deleteAll();
        authorRepository.deleteAll();
    }

    Book givenBook(String title, int copies) {
        int number = ++sequence;
        Author author = authorRepository.save(new Author("Author " + number));
        return bookRepository.save(new Book(String.format("978%010d", number), title, author, copies));
    }

    Member givenMember(String fullName) {
        return memberRepository.save(new Member(fullName, "member" + (++sequence) + "@example.com",
                MembershipStatus.ACTIVE, TODAY.minusYears(1)));
    }

    Loan givenOpenLoan(Member member, LocalDate dueOn) {
        return givenLoan(member, dueOn, null);
    }

    Loan givenReturnedLoan(Member member, LocalDate dueOn, LocalDate returnedOn) {
        return givenLoan(member, dueOn, returnedOn);
    }

    private Loan givenLoan(Member member, LocalDate dueOn, LocalDate returnedOn) {
        Book book = givenBook("Earlier Book", 2);
        if (returnedOn == null) {
            book.checkOutCopy();
            book = bookRepository.save(book);
        }
        Loan loan = new Loan();
        loan.setBook(book);
        loan.setMember(member);
        loan.setPickupBranch("Central");
        loan.setBorrowedOn(dueOn.minusDays(14));
        loan.setDueOn(dueOn);
        loan.setReturnedOn(returnedOn);
        return loanRepository.save(loan);
    }

    @TestConfiguration
    static class FixedClockConfig {

        @Bean
        @Primary
        Clock fixedClock() {
            return Clock.fixed(TODAY.atTime(10, 0).toInstant(ZoneOffset.UTC), ZoneOffset.UTC);
        }
    }
}
