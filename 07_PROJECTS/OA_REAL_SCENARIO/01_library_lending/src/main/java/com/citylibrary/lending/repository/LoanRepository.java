package com.citylibrary.lending.repository;

import com.citylibrary.lending.entity.Loan;
import java.time.LocalDate;
import java.util.List;
import org.springframework.data.jpa.repository.EntityGraph;
import org.springframework.data.jpa.repository.JpaRepository;
import org.springframework.data.jpa.repository.Query;
import org.springframework.data.repository.query.Param;

public interface LoanRepository extends JpaRepository<Loan, Long> {

    @EntityGraph(attributePaths = {"book", "member"})
    List<Loan> findByMemberIdOrderByBorrowedOnDescIdDesc(Long memberId);

    @EntityGraph(attributePaths = {"book", "member"})
    List<Loan> findByMemberIdAndReturnedOnIsNullOrderByBorrowedOnDescIdDesc(Long memberId);

    long countByMemberIdAndReturnedOnIsNull(Long memberId);

    @Query("""
            select count(l) > 0
            from Loan l
            where l.member.id = :memberId
              and l.dueOn < :today
            """)
    boolean existsOverdueLoan(@Param("memberId") Long memberId, @Param("today") LocalDate today);
}
