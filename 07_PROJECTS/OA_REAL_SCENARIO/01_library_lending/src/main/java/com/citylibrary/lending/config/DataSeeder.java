package com.citylibrary.lending.config;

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
import org.slf4j.Logger;
import org.slf4j.LoggerFactory;
import org.springframework.boot.CommandLineRunner;
import org.springframework.boot.autoconfigure.condition.ConditionalOnProperty;
import org.springframework.stereotype.Component;

@Component
@ConditionalOnProperty(name = "library.seed.enabled", havingValue = "true")
public class DataSeeder implements CommandLineRunner {

    private static final Logger log = LoggerFactory.getLogger(DataSeeder.class);

    private final AuthorRepository authorRepository;
    private final BookRepository bookRepository;
    private final MemberRepository memberRepository;
    private final LoanRepository loanRepository;
    private final Clock clock;

    public DataSeeder(AuthorRepository authorRepository, BookRepository bookRepository,
                      MemberRepository memberRepository, LoanRepository loanRepository, Clock clock) {
        this.authorRepository = authorRepository;
        this.bookRepository = bookRepository;
        this.memberRepository = memberRepository;
        this.loanRepository = loanRepository;
        this.clock = clock;
    }

    @Override
    public void run(String... args) {
        LocalDate today = LocalDate.now(clock);

        Author bloch = authorRepository.save(new Author("Joshua Bloch"));
        Author fowler = authorRepository.save(new Author("Martin Fowler"));
        Author narayan = authorRepository.save(new Author("R. K. Narayan"));

        Book effectiveJava = bookRepository.save(new Book("9780134685991", "Effective Java", bloch, 3));
        Book refactoring = bookRepository.save(new Book("9780134757599", "Refactoring", fowler, 1));
        bookRepository.save(new Book("9780143039655", "Malgudi Days", narayan, 2));

        Member asha = memberRepository.save(
                new Member("Asha Rao", "asha.rao@example.com", MembershipStatus.ACTIVE, today.minusYears(2)));
        memberRepository.save(
                new Member("Daniel Kim", "daniel.kim@example.com", MembershipStatus.ACTIVE, today.minusMonths(1)));
        memberRepository.save(
                new Member("Priya Nair", "priya.nair@example.com", MembershipStatus.SUSPENDED, today.minusYears(1)));

        loanRepository.save(pastLoan(effectiveJava, asha, today.minusDays(90), today.minusDays(80)));
        loanRepository.save(pastLoan(refactoring, asha, today.minusDays(60), today.minusDays(50)));

        log.info("Seeded {} books and {} members", bookRepository.count(), memberRepository.count());
    }

    private Loan pastLoan(Book book, Member member, LocalDate borrowedOn, LocalDate returnedOn) {
        Loan loan = new Loan();
        loan.setBook(book);
        loan.setMember(member);
        loan.setPickupBranch("Central");
        loan.setBorrowedOn(borrowedOn);
        loan.setDueOn(borrowedOn.plusDays(14));
        loan.setReturnedOn(returnedOn);
        return loan;
    }
}
