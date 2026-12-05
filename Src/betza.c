# include <stdlib.h>
# include <stdio.h>
# include <ctype.h>
# include <stdbool.h>

# include "slide.h"

# define MAX_MODIFIER_SIZE  32
# define NUL               '\0'

/*
 * Given a betza string, remove its modifiers and return them.
 * Advance the betza pointer.
 */
char * strip_modifiers (char ** betza) {
    char * modifiers = malloc ((MAX_MODIFIER_SIZE + 1) * sizeof (char));
    if (modifiers == NULL) {
        perror ("Malloc failed");
        exit (1);
    }
    * modifiers = NUL;
    /* Copy modifiers; end with NUL */
    int i = 0;
    while (** betza && islower (** betza) && i < MAX_MODIFIER_SIZE) {
        * (modifiers + i ++) = ** betza;
        * (modifiers + i)    = NUL;
       (* betza) ++;
    }

    if (** betza && islower (** betza)) {
        fprintf (stderr, "More than %d modifiers\n", MAX_MODIFIER_SIZE);
        exit (1);
    }

    return modifiers;
}

/*
 * Strip off the base movement of the betza string,
 * and set the movement in the vector.
 *
 * This can be one of the main characters, or a "(row, col)" string.
 */
void strip_base_movement (char ** betza, vector_t * vector, bool * is_slider) {
    vector -> d_row = 0;
    vector -> d_col = 0;
    * is_slider = false;

    if (** betza && isupper (** betza) && ** betza == * (* betza + 1)) {
        * is_slider = true;
        (* betza) ++;
    }

    switch (** betza) {
        case 'R':                  /* Rook         */
            * is_slider = true;    /* fall through */
        case 'W':
            vector -> d_row = 1;   /* Wazir        */
            break;

        case 'B':                  /* Bishop       */
            * is_slider = true;    /* fall through */
        case 'F':                  /* Ferz         */
            vector -> d_row = 1;
            vector -> d_col = 1;
            break;

        case 'D':                  /* Dabbaba      */
            vector -> d_row = 2;
            break;

        case 'N':                  /* Knight       */
            vector -> d_row = 2;
            vector -> d_col = 1;
            break;

        case 'A':                  /* Alfil        */
            vector -> d_row = 2;
            vector -> d_col = 2;
            break;

        case 'H':                  /* Threeleaper  */
            vector -> d_row = 3;
            break;

        case 'L':                  /* Out dated    */
        case 'C':                  /* Camel        */
            vector -> d_row = 3;
            vector -> d_col = 1;
            break;

        case 'J':                  /* Out dated   */
        case 'Z':                  /* Zebra       */
            vector -> d_row = 3;
            vector -> d_col = 2;
            break;

        case 'T':                  /* Tripper     */
            vector -> d_row = 3;
            vector -> d_col = 3;
            break;

        /*
         * Letters we recognize, but will not parse
         */
        case 'K': fprintf (stderr, "Use FW instead of K\n");   exit (1);
        case 'Q': fprintf (stderr, "Use FFWW instead of Q\n"); exit (1);

        /*
         * Parse (row, col) movement
         */
        case '(': {
           int skip = 0;
           if (sscanf (* betza, "(%hhd,%hhd)%n", &(vector -> d_row),
                                                 &(vector -> d_col),
                                                 &skip) == 2 && skip > 0) {
               (* betza) += skip - 1;  /* ** betza == ')' */
               break;
           }
           /* Fall through */
        }

        default:
            fprintf (stderr, "Failed to parse: '%s'\n", * betza);
            exit (1);
    }

    (* betza) ++;  /* Consume parsed letter (or ')') */

    return;
}


void strip_step_limits (char ** betza, step_repeat_t * min,
                                       step_repeat_t * max) {
    int skip = 0;
    step_repeat_t i, a;
    if (sscanf (* betza, "%hd-%hd%n", &i, &a, &skip) == 2) {
        * min = i;
        * max = a;
       (* betza) += skip;
    }
    if (sscanf (* betza, "%hd%n",         &a, &skip) == 1) {
        * max = a;
       (* betza) += skip;
    }
    return;
}


slide_t * parse_betza (char * betza) {
    slide_t * out = NULL;
    while (* betza) {
        char * modifiers = strip_modifiers (&betza);

        vector_t vector;
        bool is_slider = false;
        strip_base_movement (&betza, &vector, &is_slider);

        step_repeat_t min = 1;
        step_repeat_t max = is_slider ? 0 : 1;
        strip_step_limits   (&betza, &min, &max);

        printf ("vector = [%d, %d]; slide = [%d, %d]; modifiers = %s\n",
                 vector . d_row, vector . d_col, min, max, modifiers);
    }

    return out;
}


int main (int argc, char ** argv) {
    if (argc > 1) {
        char * betza = argv [1];
        slide_t * slides = parse_betza (argv [1]);
    }
    exit (0);
}
