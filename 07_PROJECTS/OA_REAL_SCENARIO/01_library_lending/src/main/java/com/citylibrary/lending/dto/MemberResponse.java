package com.citylibrary.lending.dto;

import com.citylibrary.lending.entity.MembershipStatus;
import java.time.LocalDate;

public record MemberResponse(
        Long id,
        String fullName,
        String email,
        MembershipStatus status,
        LocalDate joinedOn) {
}
