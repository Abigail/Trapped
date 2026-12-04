# ifndef __SLIDE_H__

# define __SLIDE_H__

# include "point.h"

typedef short unsigned step_repeat_t;
typedef char           vector_index_t;

typedef struct vector_t {        /* Direction of a slide                */
    vector_index_t  d_row;       /* For now, we limit it to -128 .. 127 */
    vector_index_t  d_col;
} vector_t;

typedef struct slide_t {
    vector_t        direction;   /* Which way does the piece slide? */
    step_repeat_t   min_steps;   /* Minimum steps to be taken       */
    step_repeat_t   max_steps;   /* Maximum steps to be taken       */

    jump_t (* jump) (struct slide_t self, step_repeat_t step);
} slide_t;


# endif
