package com.citylibrary.lending.config;

import org.springframework.boot.context.properties.ConfigurationProperties;

@ConfigurationProperties(prefix = "library.loans")
public record LoanPolicyProperties(int maxActivePerMember, int defaultPeriodDays) {
}
