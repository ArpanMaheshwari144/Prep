package com.citylibrary.lending.service;

import com.citylibrary.lending.dto.CreateMemberRequest;
import com.citylibrary.lending.dto.MemberResponse;
import com.citylibrary.lending.entity.Member;
import com.citylibrary.lending.exception.BusinessRuleException;
import com.citylibrary.lending.exception.ResourceNotFoundException;
import com.citylibrary.lending.mapper.MemberMapper;
import com.citylibrary.lending.repository.MemberRepository;
import java.time.Clock;
import java.time.LocalDate;
import org.springframework.stereotype.Service;
import org.springframework.transaction.annotation.Transactional;

@Service
@Transactional(readOnly = true)
public class MemberService {

    private final MemberRepository memberRepository;
    private final MemberMapper memberMapper;
    private final Clock clock;

    public MemberService(MemberRepository memberRepository, MemberMapper memberMapper, Clock clock) {
        this.memberRepository = memberRepository;
        this.memberMapper = memberMapper;
        this.clock = clock;
    }

    public MemberResponse getMember(Long id) {
        return memberRepository.findById(id)
                .map(memberMapper::toResponse)
                .orElseThrow(() -> new ResourceNotFoundException("Member", id));
    }

    @Transactional
    public MemberResponse register(CreateMemberRequest request) {
        if (memberRepository.existsByEmailIgnoreCase(request.email())) {
            throw new BusinessRuleException("Email " + request.email() + " is already registered");
        }
        Member member = memberRepository.save(memberMapper.toEntity(request, LocalDate.now(clock)));
        return memberMapper.toResponse(member);
    }
}
