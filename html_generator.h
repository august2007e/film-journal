#ifndef HTML_GENERATOR_H
#define HTML_GENERATOR_H

#include <stdio.h>

int htmlStartPage(FILE *file, const char *title, const char *cssFile);
int htmlEndPage(FILE *file);

int htmlHeader(FILE *file, const char *eyebrow,
               const char *title, const char *subtitle);

int htmlMeta(FILE *file, const char *genre, const char *year);

int htmlSectionStart(FILE *file, const char *className,
                     const char *eyebrow, const char *title);
int htmlSectionEnd(FILE *file);

int htmlHeading(FILE *file, int level, const char *text);
int htmlParagraph(FILE *file, const char *text);

int htmlImage(FILE *file, const char *src,
              const char *alt, const char *className);

int htmlRating(FILE *file, int rating);

int htmlColorSwatch(FILE *file, const char *color);

int htmlFooter(FILE *file, const char *title,
               const char *description, const char *copyright);

#endif
