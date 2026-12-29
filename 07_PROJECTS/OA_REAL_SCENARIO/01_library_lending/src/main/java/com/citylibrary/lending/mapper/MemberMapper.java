package com.citylibrary.lending.mapper;

import com.citylibrary.lending.dto.CreateMemberRequest;
import com.citylibrary.lending.dto.MemberResponse;
import com.citylibrary.lending.entity.Member;
import com.citylibrary.lending.entity.MembershipStatus;
import java.time.LocalDate;
import org.springframework.stereotype.Component;

@Component
public class MemberMapper {

    public Member toEntity(CreateMemberRequest request, LocalDate joinedOn) {
        return new Member(request.fullName().trim(), request.email(), MembershipStatus.ACTIVE, joinedOn);
    }

    public MemberResponse toResponse(Member member) {
        return new MemberResponse(
                member.getId(),
                member.getFullName(),
                member.getEmail(),
                member.getStatus(),
                member.getJoinedOn());
    }
}
