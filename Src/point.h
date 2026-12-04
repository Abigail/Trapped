# ifndef __POINT_H__

# define __POINT_H__

# define  ROW  0
# define  COL  1

typedef int coordinate_t;   /* Single coordinate on the board    */
typedef struct point_t {    /* A point on the board              */
    coordinate_t  row;
    coordinate_t  col;
} point_t;
typedef struct jump_t {     /* A single jump -- relative to the  */
    coordinate_t  d_row;    /* starting position of the piece    */
    coordinate_t  d_col;
} jump_t;

# endif
