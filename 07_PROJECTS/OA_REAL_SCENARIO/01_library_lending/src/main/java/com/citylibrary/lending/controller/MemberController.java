package com.citylibrary.lending.controller;

import com.citylibrary.lending.dto.CreateMemberRequest;
import com.citylibrary.lending.dto.LoanResponse;
import com.citylibrary.lending.dto.MemberResponse;
import com.citylibrary.lending.service.LoanService;
import com.citylibrary.lending.service.MemberService;
import jakarta.validation.Valid;
import java.util.List;
import org.springframework.http.HttpStatus;
import org.springframework.web.bind.annotation.GetMapping;
import org.springframework.web.bind.annotation.PathVariable;
import org.springframework.web.bind.annotation.PostMapping;
import org.springframework.web.bind.annotation.RequestBody;
import org.springframework.web.bind.annotation.RequestMapping;
import org.springframework.web.bind.annotation.RequestParam;
import org.springframework.web.bind.annotation.ResponseStatus;
import org.springframework.web.bind.annotation.RestController;

@RestController
@RequestMapping("/api/members")
public class MemberController {

    private final MemberService memberService;
    private final LoanService loanService;

    public MemberController(MemberService memberService, LoanService loanService) {
        this.memberService = memberService;
        this.loanService = loanService;
    }

    @GetMapping("/{id}")
    public MemberResponse getMember(@PathVariable Long id) {
        return memberService.getMember(id);
    }

    @PostMapping
    @ResponseStatus(HttpStatus.CREATED)
    public MemberResponse register(@Valid @RequestBody CreateMemberRequest request) {
        return memberService.register(request);
    }

    @GetMapping("/{id}/loans")
    public List<LoanResponse> getLoans(@PathVariable Long id,
                                       @RequestParam(defaultValue = "false") boolean activeOnly) {
        return loanService.getLoansForMember(id, activeOnly);
    }
}
