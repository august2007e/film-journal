#include <stdio.h>
#include "html_generator.h"

int main()
{
    FILE *file;
    double average;

    int plotRating = 5;
    int cinematographyRating = 5;
    int charactersRating = 4;
    int endingRating = 5;

    average = (plotRating + cinematographyRating +
               charactersRating + endingRating) / 4.0;

    file = fopen("index.html", "w");

    if (file == NULL) {
        printf("Could not create HTML file.\n");
        return 1;
    }

    /* Start the website */
    htmlStartPage(file, "The Film Journal", "style.css");

    /* Main header */
    htmlHeader(file,
               "A PERSONAL CINEMA JOURNAL",
               "The Odyssey",
               "A legendary journey. An unforgettable story.");

    /* Movie information */
    htmlSectionStart(file, "movie-section",
                     "FEATURED REVIEW", "The Odyssey");

    htmlMeta(file, "Adventure / Fantasy / Epic", "2026");

    htmlHeading(file, 3, "Synopsis");

    htmlParagraph(file,
        "An epic journey through ancient mythology, exploring "
        "adventure, destiny, courage and the power of storytelling.");

    htmlHeading(file, 3, "Acting & Characters");

    htmlParagraph(file,
        "The characters bring the legendary story to life, "
        "creating an emotional journey filled with memorable performances.");

    htmlHeading(file, 3, "Cinematography");

    htmlParagraph(file,
        "Grand landscapes, dramatic lighting and immersive visuals "
        "create a spectacular cinematic experience.");

    htmlHeading(file, 3, "The Ending");

    htmlParagraph(file,
        "A powerful conclusion to an unforgettable mythological journey.");

    htmlSectionEnd(file);

    /* Ratings */
    htmlSectionStart(file, "ratings-section",
                     "THE SCORE", "Our Ratings");

    fprintf(file, "<div class=\"rating-grid\">\n");

    htmlHeading(file, 3, "Plot");
    htmlRating(file, plotRating);

    htmlHeading(file, 3, "Cinematography");
    htmlRating(file, cinematographyRating);

    htmlHeading(file, 3, "Characters");
    htmlRating(file, charactersRating);

    htmlHeading(file, 3, "Ending");
    htmlRating(file, endingRating);

    fprintf(file, "</div>\n");

    fprintf(file, "<div class=\"overall-rating\">\n");
    fprintf(file, "<span>OVERALL RATING</span>\n");
    fprintf(file, "<strong>%.1f / 5</strong>\n", average);
    fprintf(file, "</div>\n");

    htmlSectionEnd(file);

    /* Movie colour palette */
    htmlSectionStart(file, "palette-section",
                     "THE VISUAL IDENTITY", "Film Colour Palette");

    fprintf(file, "<div class=\"color-palette\">\n");

    htmlColorSwatch(file, "#101C36");
    htmlColorSwatch(file, "#B9C1CA");
    htmlColorSwatch(file, "#D77B37");

    fprintf(file, "</div>\n");

    htmlSectionEnd(file);

    /* Favourite quote */
    htmlSectionStart(file, "quote-section",
                     "A FAVOURITE MOMENT", "Words Worth Remembering");

    fprintf(file, "<blockquote>\n");

    htmlParagraph(file,
        "A journey is best measured in memories, not miles.");

    fprintf(file, "</blockquote>\n");

    htmlSectionEnd(file);

    /* Recommended films */
    htmlSectionStart(file, "recommendations-section",
                     "MORE FILMS TO EXPLORE",
                     "Recommended Films");

    fprintf(file, "<div class=\"recommendation-grid\">\n");

    fprintf(file, "<div class=\"recommendation-card\">\n");
    htmlImage(file, "jaws.jpg",
              "Jaws movie poster", "recommendation-poster");
    htmlHeading(file, 3, "Jaws");
    htmlParagraph(file,
        "A thrilling story that changed the world of cinema.");
    fprintf(file, "</div>\n");

    fprintf(file, "<div class=\"recommendation-card\">\n");
    htmlImage(file, "oppenheimer.jpg",
              "Oppenheimer movie poster", "recommendation-poster");
    htmlHeading(file, 3, "Oppenheimer");
    htmlParagraph(file,
        "A powerful historical drama about ambition and science.");
    fprintf(file, "</div>\n");

    fprintf(file, "<div class=\"recommendation-card\">\n");
    htmlImage(file, "titanic.jpg",
              "Titanic movie poster", "recommendation-poster");
    htmlHeading(file, 3, "Titanic");
    htmlParagraph(file,
        "An unforgettable story of love and tragedy.");
    fprintf(file, "</div>\n");

    fprintf(file, "<div class=\"recommendation-card\">\n");
    htmlImage(file, "western.jpg",
              "Western movie poster", "recommendation-poster");
    htmlHeading(file, 3, "Western");
    htmlParagraph(file,
        "A journey into the classic world of the Wild West.");
    fprintf(file, "</div>\n");

    fprintf(file, "</div>\n");

    htmlSectionEnd(file);

    /* Footer */
    htmlFooter(file,
               "The Film Journal",
               "A personal collection of stories told through cinema.",
               "Created with HTML Generator Module.");

    /* Finish the website */
    htmlEndPage(file);

    fclose(file);

    printf("Website successfully created: index.html\n");

    return 0;
}
