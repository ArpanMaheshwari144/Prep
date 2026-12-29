package com.citylibrary.lending;

import static org.hamcrest.Matchers.hasSize;
import static org.springframework.test.web.servlet.request.MockMvcRequestBuilders.get;
import static org.springframework.test.web.servlet.request.MockMvcRequestBuilders.post;
import static org.springframework.test.web.servlet.result.MockMvcResultMatchers.jsonPath;
import static org.springframework.test.web.servlet.result.MockMvcResultMatchers.status;

import org.junit.jupiter.api.DisplayName;
import org.junit.jupiter.api.Test;
import org.springframework.http.MediaType;

class CatalogApiTest extends IntegrationTestBase {

    @Test
    @DisplayName("POST /api/books adds a book with all copies available")
    void addsBook() throws Exception {
        mockMvc.perform(post("/api/books").contentType(MediaType.APPLICATION_JSON).content("""
                        {"isbn": "9780132350884", "title": "Clean Code",
                         "authorName": "Robert C. Martin", "totalCopies": 4}
                        """))
                .andExpect(status().isCreated())
                .andExpect(jsonPath("$.authorName").value("Robert C. Martin"))
                .andExpect(jsonPath("$.totalCopies").value(4))
                .andExpect(jsonPath("$.availableCopies").value(4));
    }

    @Test
    @DisplayName("GET /api/books filters by part of the title")
    void searchesByTitle() throws Exception {
        givenBook("Effective Java", 1);
        givenBook("Java Concurrency in Practice", 1);
        givenBook("Refactoring", 1);

        mockMvc.perform(get("/api/books").param("title", "java"))
                .andExpect(status().isOk())
                .andExpect(jsonPath("$", hasSize(2)))
                .andExpect(jsonPath("$[0].title").value("Effective Java"))
                .andExpect(jsonPath("$[1].title").value("Java Concurrency in Practice"));
    }
}
