package com.citylibrary.lending.service;

import com.citylibrary.lending.config.LoanPolicyProperties;
import com.citylibrary.lending.dto.CreateLoanRequest;
import com.citylibrary.lending.dto.LoanResponse;
import com.citylibrary.lending.entity.Book;
import com.citylibrary.lending.entity.Loan;
import com.citylibrary.lending.entity.Member;
import com.citylibrary.lending.exception.BusinessRuleException;
import com.citylibrary.lending.exception.ResourceNotFoundException;
import com.citylibrary.lending.mapper.LoanMapper;
import com.citylibrary.lending.repository.BookRepository;
import com.citylibrary.lending.repository.LoanRepository;
import com.citylibrary.lending.repository.MemberRepository;
import java.time.Clock;
import java.time.LocalDate;
import java.util.List;
import org.springframework.stereotype.Service;
import org.springframework.transaction.annotation.Transactional;

@Service
@Transactional(readOnly = true)
public class LoanService {

    private final LoanRepository loanRepository;
    private final BookRepository bookRepository;
    private final MemberRepository memberRepository;
    private final LoanMapper loanMapper;
    private final LoanPolicyProperties policy;
    private final Clock clock;

    public LoanService(LoanRepository loanRepository, BookRepository bookRepository,
                       MemberRepository memberRepository, LoanMapper loanMapper,
                       LoanPolicyProperties policy, Clock clock) {
        this.loanRepository = loanRepository;
        this.bookRepository = bookRepository;
        this.memberRepository = memberRepository;
        this.loanMapper = loanMapper;
        this.policy = policy;
        this.clock = clock;
    }

    public List<LoanResponse> getLoansForMember(Long memberId, boolean activeOnly) {
        if (!memberRepository.existsById(memberId)) {
            throw new ResourceNotFoundException("Member", memberId);
        }
        List<Loan> loans = activeOnly
                ? loanRepository.findByMemberIdAndReturnedOnIsNullOrderByBorrowedOnDescIdDesc(memberId)
                : loanRepository.findByMemberIdOrderByBorrowedOnDescIdDesc(memberId);
        return loans.stream().map(loanMapper::toResponse).toList();
    }

    public LoanResponse borrowBook(CreateLoanRequest request) {
        Book book = bookRepository.findById(request.bookId())
                .orElseThrow(() -> new ResourceNotFoundException("Book", request.bookId()));
        Member member = memberRepository.findById(request.memberId())
                .orElseThrow(() -> new ResourceNotFoundException("Member", request.memberId()));
        LocalDate today = LocalDate.now(clock);

        checkMemberCanBorrow(member, today);
        if (!book.hasAvailableCopy()) {
            throw new BusinessRuleException("No copies of '" + book.getTitle() + "' are available");
        }

        book.checkOutCopy();
        Loan loan = loanRepository.save(
                loanMapper.toEntity(request, book, member, today, policy.defaultPeriodDays()));
        return loanMapper.toResponse(loan);
    }

    @Transactional
    public LoanResponse returnBook(Long loanId) {
        Loan loan = loanRepository.findById(loanId)
                .orElseThrow(() -> new ResourceNotFoundException("Loan", loanId));
        if (loan.isReturned()) {
            throw new BusinessRuleException("Loan " + loanId + " has already been returned");
        }
        loan.setReturnedOn(LocalDate.now(clock));
        loan.getBook().checkInCopy();
        return loanMapper.toResponse(loan);
    }

    private void checkMemberCanBorrow(Member member, LocalDate today) {
        if (!member.isActive()) {
            throw new BusinessRuleException("Membership is suspended");
        }
        if (loanRepository.existsOverdueLoan(member.getId(), today)) {
            throw new BusinessRuleException("Member has an overdue loan");
        }
        if (loanRepository.countByMemberIdAndReturnedOnIsNull(member.getId()) >= policy.maxActivePerMember()) {
            throw new BusinessRuleException(
                    "Member already has the maximum of " + policy.maxActivePerMember() + " active loans");
        }
    }
}
