
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "html_generator.h"

static void writeEscaped(FILE *file, const char *text)
{
    int i;

    if (text == NULL) return;

    for (i = 0; text[i] != '\0'; i++) {
        switch (text[i]) {
            case '&': fprintf(file, "&amp;"); break;
            case '<': fprintf(file, "&lt;"); break;
            case '>': fprintf(file, "&gt;"); break;
            case '"': fprintf(file, "&quot;"); break;
            case '\'': fprintf(file, "&#39;"); break;
            default: fputc(text[i], file);
        }
    }
}

int htmlStartPage(FILE *file, const char *title, const char *cssFile)
{
    if (file == NULL || title == NULL || cssFile == NULL) return 0;

    fprintf(file, "<!DOCTYPE html>\n<html lang=\"en\">\n<head>\n");
    fprintf(file, "<meta charset=\"UTF-8\">\n");
    fprintf(file, "<meta name=\"viewport\" content=\"width=device-width, initial-scale=1.0\">\n");
    fprintf(file, "<title>");
    writeEscaped(file, title);
    fprintf(file, "</title>\n");
    fprintf(file, "<link rel=\"stylesheet\" href=\"");
    writeEscaped(file, cssFile);
    fprintf(file, "\">\n");
    fprintf(file, "</head>\n<body>\n<main class=\"page\">\n");

    return !ferror(file);
}

int htmlEndPage(FILE *file)
{
    if (file == NULL) return 0;

    fprintf(file, "</main>\n</body>\n</html>\n");

    return !ferror(file);
}

int htmlHeader(FILE *file, const char *eyebrow,
               const char *title, const char *subtitle)
{
    if (file == NULL || eyebrow == NULL ||
        title == NULL || subtitle == NULL) return 0;

    fprintf(file, "<header class=\"hero\" id=\"top\">\n");
    fprintf(file, "<div class=\"hero-content\">\n");

    fprintf(file, "<p class=\"eyebrow\">");
    writeEscaped(file, eyebrow);
    fprintf(file, "</p>\n");

    fprintf(file, "<h1>");
    writeEscaped(file, title);
    fprintf(file, "</h1>\n");

    fprintf(file, "<p class=\"hero-subtitle\">");
    writeEscaped(file, subtitle);
    fprintf(file, "</p>\n");

    fprintf(file, "</div>\n</header>\n");

    return !ferror(file);
}

int htmlMeta(FILE *file, const char *genre, const char *year)
{
    if (file == NULL || genre == NULL || year == NULL) return 0;

    fprintf(file, "<div class=\"movie-meta\">");

    writeEscaped(file, genre);

    fprintf(file, " <span>•</span> ");

    writeEscaped(file, year);

    fprintf(file, "</div>\n");

    return !ferror(file);
}

int htmlSectionStart(FILE *file, const char *className,
                     const char *eyebrow, const char *title)
{
    if (file == NULL || className == NULL ||
        eyebrow == NULL || title == NULL) return 0;

    fprintf(file, "<section class=\"");
    writeEscaped(file, className);
    fprintf(file, "\">\n");

    fprintf(file, "<p class=\"eyebrow\">");
    writeEscaped(file, eyebrow);
    fprintf(file, "</p>\n");

    fprintf(file, "<h2>");
    writeEscaped(file, title);
    fprintf(file, "</h2>\n");

    return !ferror(file);
}

int htmlSectionEnd(FILE *file)
{
    if (file == NULL) return 0;

    fprintf(file, "</section>\n");

    return !ferror(file);
}

int htmlHeading(FILE *file, int level, const char *text)
{
    if (file == NULL || text == NULL || level < 1 || level > 6) return 0;

    fprintf(file, "<h%d>", level);
    writeEscaped(file, text);
    fprintf(file, "</h%d>\n", level);

    return !ferror(file);
}

int htmlParagraph(FILE *file, const char *text)
{
    if (file == NULL || text == NULL) return 0;

    fprintf(file, "<p>");
    writeEscaped(file, text);
    fprintf(file, "</p>\n");

    return !ferror(file);
}

int htmlImage(FILE *file, const char *src,
              const char *alt, const char *className)
{
    if (file == NULL || src == NULL ||
        alt == NULL || className == NULL) return 0;

    fprintf(file, "<img src=\"");
    writeEscaped(file, src);

    fprintf(file, "\" alt=\"");
    writeEscaped(file, alt);

    fprintf(file, "\" class=\"");
    writeEscaped(file, className);

    fprintf(file, "\">\n");

    return !ferror(file);
}

int htmlRating(FILE *file, int rating)
{
    int i;

    if (file == NULL || rating < 0 || rating > 5) return 0;

    fprintf(file, "<div class=\"rating\">");

    for (i = 0; i < 5; i++) {
        if (i < rating)
            fprintf(file, "<span class=\"star filled\">★</span>");
        else
            fprintf(file, "<span class=\"star\">★</span>");
    }

    fprintf(file, "<span class=\"rating-number\">%d/5</span>", rating);
    fprintf(file, "</div>\n");

    return !ferror(file);
}

int htmlColorSwatch(FILE *file, const char *color)
{
    int i;

    if (file == NULL || color == NULL) return 0;

    /* Allow CSS color names or six-digit HEX colors. */
    if (color[0] == '#') {
        if (strlen(color) != 7) return 0;

        for (i = 1; i < 7; i++) {
            if (!isxdigit((unsigned char)color[i])) return 0;
        }
    }
    else {
        if (strlen(color) == 0) return 0;

        for (i = 0; color[i] != '\0'; i++) {
            if (!isalpha((unsigned char)color[i])) return 0;
        }
    }

    fprintf(file, "<div class=\"color-item\">");
    fprintf(file, "<span class=\"color-swatch\" style=\"background-color:");
    fprintf(file, "%s\"></span>", color);
    fprintf(file, "<span class=\"color-name\">");

    writeEscaped(file, color);

    fprintf(file, "</span></div>\n");

    return !ferror(file);
}

int htmlFooter(FILE *file, const char *title,
               const char *description, const char *copyright)
{
    if (file == NULL || title == NULL ||
        description == NULL || copyright == NULL) return 0;

    fprintf(file, "<footer class=\"footer\">\n");

    fprintf(file, "<h2>");
    writeEscaped(file, title);
    fprintf(file, "</h2>\n");

    fprintf(file, "<p>");
    writeEscaped(file, description);
    fprintf(file, "</p>\n");

    fprintf(file, "<small>");
    writeEscaped(file, copyright);
    fprintf(file, "</small>\n");

    fprintf(file, "</footer>\n");

    return !ferror(file);
}
