# include <stdlib.h>
# include <stdio.h>
# include <assert.h>
# include <ctype.h>

# include "slide.h"
# include "point.h"

# define sign(x) (x < 0 ? -1 : x > 0 ? 1 : 0)

/*
 * Default slide action, given a slide, and a step number
 */
jump_t default_slide (slide_t self, step_repeat_t step) {
    jump_t jump;
    assert (self . min_steps <= step);
    assert (self . max_steps >= step || self . max_steps == 0);
    jump . d_row = step * self . direction . d_row;
    jump . d_col = step * self . direction . d_col;
    return jump;
}


/*
 * Rotate a vector by 1/8 of a turn, counterclockwise
 */
vector_t ccw8 (vector_t in) {
    vector_t out;

    vector_index_t in_row = in . d_row;
    vector_index_t in_col = in . d_col;

    /*
     * Make sure we're an oblique vector 
     */
    assert (in_row != 0);
    assert (in_col != 0);
    assert (abs (in_row) != abs (in_col));

    if (sign (in_row) == sign (in_col)) {
        /* First or third quadrant */
        if (abs (in_row) > abs (in_col)) {
            /* Flip in y = 0 */
            out . d_row =  in_row;
            out . d_col = -in_col;
        }
        else {
            /* Flip in x = y */
            out . d_row =  in_col;
            out . d_col =  in_row;
        }
    }
    else {
        /* Second or fourth quadrant */
        if (abs (in_col) > abs (in_row)) {
            /* Flip in x = 0 */
            out . d_row = -in_row;
            out . d_col =  in_col;
        }
        else {
            /* Flip in x = -y */
            out . d_row = sign (in_row) * abs (in_col);
            out . d_col = sign (in_col) * abs (in_row);
        }
    }

    return out;
}


int main () {
    vector_t in;
    in . d_col = 2;
    in . d_row = 1;

    for (int i = 1; i <= 8; i ++) {
        vector_t next = ccw8 (in);
        printf ("[%d, %d]\n", next . d_col, next . d_row);
        in = next;
    }

    exit (0);
}
