/* The layouts of the livery editor that are not of 1996: a design is a set of rules that give the paint of a car to
 * groups by where it lies, so that the same shapes can be had in any colours.
 *
 * A rule looks at a point of the paint of a picture in the frame of the car:
 *
 *   u  runs along the car, from 0 at the rear wing to 1 at the nose tip;
 *   w  runs across it, from 0 at the spine to 1 at the outer edge. In the side view, which shows the outside of the
 *      car, the spine is the top of the car and the outer edge the floor, so that a band along the sidepods of the
 *      car from above is a band along the lower body from the side.
 *
 * A rule takes the points with u + slope * w in [u0, u1) and w in [w0, w1) and gives them to its group. The first rule
 * that holds wins; what no rule takes belongs to group 0, the body. The frames of the pictures are found from their
 * paint when the design is first used, so that they hold for any pictures of the game.
 *
 * Where the car from above has its parts (u):
 *
 *   0.00 - 0.11  rear wing        0.26 - 0.58  sidepods, out to w = 1
 *   0.11 - 0.26  engine cover     0.58 - 0.84  nose
 *   0.11 - 0.24  airbox, w < 0.35 0.84 - 1.00  front wing
 *
 * A scene (a car in front of a track, a crowd or a film) shows no part of the car that a rule could tell from
 * another. So a design also says which of its groups the paint of a scene takes for every group of the livery of
 * 1996 that the picture has: scene[group of 1996] is the group of the design.
 */
#ifndef GPM2X_LIVERY_DESIGNS_H
#define GPM2X_LIVERY_DESIGNS_H

#define ANY_LOW (-2.0)  /* a bound that every u and every w passes */
#define ANY_HIGH (3.0)

struct livery_rule {
    int group;
    double u0, u1;
    double w0, w1;
    double slope;
};

#define LIVERY_RULES 6

struct livery_design {
    const char *name;
    int groups;
    unsigned char colour[LIVERY_GROUPS][3]; /* what the design looks like before a preset or the player changes it */
    unsigned char scene[LIVERY_GROUPS];     /* the group of a scene for every group of 1996 */
    int rules;
    struct livery_rule rule[LIVERY_RULES];
};

static const struct livery_design livery_designs[LIVERY_DESIGNS] = {
    /* 0: one colour over the whole car. */
    { "Plain", 1, { { 205, 30, 35 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 },
                    { 0, 0, 0 } },
      { 0, 0, 0, 0, 0, 0, 0, 0 }, 0, { { 0, 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0 },
                                     { 0, 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0 } } },
    /* 1: the front wing and the rear wing in a second colour. */
    { "Wings", 2, { { 232, 234, 238 }, { 20, 20, 22 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 },
                    { 0, 0, 0 }, { 0, 0, 0 } },
      { 0, 1, 1, 1, 1, 1, 1, 1 }, 2,
      { { 1, 0.84, ANY_HIGH, ANY_LOW, ANY_HIGH, 0.0 }, { 1, ANY_LOW, 0.115, ANY_LOW, ANY_HIGH, 0.0 },
        { 0, 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0 } } },
    /* 2: the nose, the front wing and the rear wing in a second colour. */
    { "Nose and wings", 2, { { 20, 30, 90 }, { 210, 25, 35 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 },
                             { 0, 0, 0 }, { 0, 0, 0 } },
      { 0, 1, 1, 1, 1, 1, 1, 1 }, 2,
      { { 1, 0.58, ANY_HIGH, ANY_LOW, ANY_HIGH, 0.0 }, { 1, ANY_LOW, 0.115, ANY_LOW, ANY_HIGH, 0.0 },
        { 0, 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0 } } },
    /* 3: the nose alone in a second colour. */
    { "Nose", 2, { { 240, 240, 240 }, { 20, 100, 60 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 },
                   { 0, 0, 0 }, { 0, 0, 0 } },
      { 0, 1, 1, 1, 1, 1, 1, 1 }, 1,
      { { 1, 0.58, 0.84, ANY_LOW, ANY_HIGH, 0.0 }, { 0, 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0 } } },
    /* 4: a stripe along the spine. */
    { "Spine stripe", 2, { { 240, 240, 240 }, { 20, 60, 150 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 },
                           { 0, 0, 0 }, { 0, 0, 0 } },
      { 0, 1, 1, 1, 1, 1, 1, 1 }, 1,
      { { 1, ANY_LOW, ANY_HIGH, ANY_LOW, 0.16, 0.0 }, { 0, 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0 } } },
    /* 5: the sidepods in a second colour. */
    { "Sidepods", 2, { { 200, 205, 210 }, { 0, 200, 180 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 },
                       { 0, 0, 0 }, { 0, 0, 0 } },
      { 0, 1, 1, 1, 1, 1, 1, 1 }, 1,
      { { 1, 0.20, 0.62, 0.45, ANY_HIGH, 0.0 }, { 0, 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0 } } },
    /* 6: a band that sweeps from the rear of the spine to the front corners. */
    { "Sweep", 2, { { 245, 245, 245 }, { 200, 25, 35 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 },
                    { 0, 0, 0 }, { 0, 0, 0 } },
      { 0, 1, 1, 1, 1, 1, 1, 1 }, 1,
      { { 1, 0.15, 0.45, ANY_LOW, ANY_HIGH, -0.6 }, { 0, 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0 } } },
    /* 7: the front half in a second colour. */
    { "Two-tone", 2, { { 200, 205, 210 }, { 255, 105, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 },
                       { 0, 0, 0 }, { 0, 0, 0 } },
      { 0, 1, 1, 1, 1, 1, 1, 1 }, 1,
      { { 1, 0.50, ANY_HIGH, ANY_LOW, ANY_HIGH, 0.0 }, { 0, 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0 } } },
    /* 8: the engine cover in a second colour. */
    { "Engine cover", 2, { { 20, 30, 90 }, { 255, 210, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 },
                           { 0, 0, 0 }, { 0, 0, 0 } },
      { 0, 1, 1, 1, 1, 1, 1, 1 }, 1,
      { { 1, 0.115, 0.30, ANY_LOW, ANY_HIGH, 0.0 }, { 0, 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0 } } },
    /* 9: two stripes along the body. */
    { "Stripes", 3, { { 240, 240, 240 }, { 200, 25, 35 }, { 20, 60, 150 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 },
                      { 0, 0, 0 }, { 0, 0, 0 } },
      { 0, 1, 2, 2, 2, 2, 2, 2 }, 2,
      { { 1, ANY_LOW, ANY_HIGH, 0.08, 0.20, 0.0 }, { 2, ANY_LOW, ANY_HIGH, 0.26, 0.38, 0.0 },
        { 0, 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0 } } },
    /* 10: the lower body, out to the edges, in a second colour. */
    { "Lower body", 2, { { 20, 20, 22 }, { 200, 160, 60 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 },
                         { 0, 0, 0 }, { 0, 0, 0 } },
      { 0, 1, 1, 1, 1, 1, 1, 1 }, 1,
      { { 1, ANY_LOW, ANY_HIGH, 0.55, ANY_HIGH, 0.0 }, { 0, 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0 } } },
    /* 11: the airbox and both wings in a second colour. */
    { "Airbox and wings", 2, { { 20, 30, 90 }, { 255, 210, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 },
                               { 0, 0, 0 }, { 0, 0, 0 } },
      { 0, 1, 1, 1, 1, 1, 1, 1 }, 3,
      { { 1, 0.10, 0.24, ANY_LOW, 0.35, 0.0 }, { 1, 0.84, ANY_HIGH, ANY_LOW, ANY_HIGH, 0.0 },
        { 1, ANY_LOW, 0.115, ANY_LOW, ANY_HIGH, 0.0 }, { 0, 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0, 0 } } },
    /* 12: the front wing and the rear wing each in a colour of their own. */
    { "Wings apart", 3, { { 232, 234, 238 }, { 20, 20, 22 }, { 200, 25, 35 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 },
                          { 0, 0, 0 }, { 0, 0, 0 } },
      { 0, 1, 2, 2, 2, 2, 2, 2 }, 2,
      { { 1, 0.84, ANY_HIGH, ANY_LOW, ANY_HIGH, 0.0 }, { 2, ANY_LOW, 0.115, ANY_LOW, ANY_HIGH, 0.0 },
        { 0, 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0 } } },
    /* 13: the nose and the front wing in one colour, the rear wing in another. */
    { "Nose and wings apart", 3, { { 20, 30, 90 }, { 255, 210, 0 }, { 240, 240, 240 }, { 0, 0, 0 }, { 0, 0, 0 },
                                   { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 } },
      { 0, 1, 2, 2, 2, 2, 2, 2 }, 2,
      { { 1, 0.58, ANY_HIGH, ANY_LOW, ANY_HIGH, 0.0 }, { 2, ANY_LOW, 0.115, ANY_LOW, ANY_HIGH, 0.0 },
        { 0, 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0 } } },
    /* 14: the nose and the airbox in a second colour. */
    { "Nose and airbox", 2, { { 20, 30, 90 }, { 255, 210, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 },
                              { 0, 0, 0 }, { 0, 0, 0 } },
      { 0, 1, 1, 1, 1, 1, 1, 1 }, 2,
      { { 1, 0.58, 0.84, ANY_LOW, ANY_HIGH, 0.0 }, { 1, 0.10, 0.24, ANY_LOW, 0.35, 0.0 },
        { 0, 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0 } } }
};

/* The table must hold as many as livery.h promises. */
typedef char livery_designs_count[(sizeof(livery_designs) / sizeof(livery_designs[0])) == LIVERY_DESIGNS ? 1 : -1];

#endif
