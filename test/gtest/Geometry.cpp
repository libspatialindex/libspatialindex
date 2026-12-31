/*
 * Codex wrote this gtest port of the original geometry intersection test.
 * The old standalone test program has been converted into individual
 * GoogleTest cases that exercise LineSegment and Region intersection logic
 * directly through the libspatialindex C++ API.
 */

#include <spatialindex/SpatialIndex.h>

#include "test.h"

TEST(GeometryLineSegmentTest, IntersectsLineSegments) {
    double c1[2] = {1.0, 0.0};
    double c2[2] = {3.0, 2.0};
    double c3[2] = {2.0, 0.0};
    double c4[2] = {2.0, 4.0};
    double c3a[2] = {2.0, 3.0};

    SpatialIndex::Point p1(c1, 2);
    SpatialIndex::Point p2(c2, 2);
    SpatialIndex::Point p3(c3, 2);
    SpatialIndex::Point p4(c4, 2);
    SpatialIndex::Point p3a(c3a, 2);

    SpatialIndex::LineSegment ls1(p1, p2);
    SpatialIndex::LineSegment ls2(p3, p4);
    SpatialIndex::LineSegment ls3(p3a, p4);

    EXPECT_TRUE(ls1.intersectsShape(ls2));
    EXPECT_FALSE(ls1.intersectsShape(ls3));
}

TEST(GeometryLineSegmentTest, IntersectsRegions) {
    double c1[2] = {1.0, 0.0};
    double c2[2] = {3.0, 2.0};
    double c5[2] = {1.0, 1.0};
    double c6[2] = {2.5, 3.0};
    double c7[2] = {1.0, 2.0};
    double c8[2] = {0.0, -1.0};
    double c9[2] = {4.0, 3.0};

    SpatialIndex::Point p1(c1, 2);
    SpatialIndex::Point p2(c2, 2);
    SpatialIndex::Point p5(c5, 2);
    SpatialIndex::Point p6(c6, 2);
    SpatialIndex::Point p7(c7, 2);
    SpatialIndex::Point p8(c8, 2);
    SpatialIndex::Point p9(c9, 2);

    SpatialIndex::LineSegment ls1(p1, p2);
    SpatialIndex::Region r1(p5, p6);
    SpatialIndex::Region r2(p7, p6);
    SpatialIndex::Region r3(p8, p9);

    EXPECT_TRUE(r1.intersectsShape(ls1));
    EXPECT_TRUE(ls1.intersectsShape(r1));

    EXPECT_FALSE(r2.intersectsShape(ls1));
    EXPECT_FALSE(ls1.intersectsShape(r2));

    EXPECT_TRUE(r3.intersectsShape(ls1));
    EXPECT_TRUE(ls1.intersectsShape(r3));
}

TEST(GeometryLineSegmentTest, IntersectsPointRegions) {
    const double a[2] = {1.0, 0.0};
    const double b[2] = {-1.0, 2.0};
    const double origin[2] = {0.0, 0.0};
    const double middle[2] = {0.0, 1.0};
    const SpatialIndex::LineSegment segment(a, b, 2);
    const SpatialIndex::Region offLine(origin, origin, 2);
    const SpatialIndex::Region onLine(middle, middle, 2);

    EXPECT_FALSE(segment.intersectsRegion(offLine));
    EXPECT_FALSE(offLine.intersectsShape(segment));
    EXPECT_TRUE(segment.intersectsRegion(onLine));
    EXPECT_TRUE(onLine.intersectsShape(segment));
}

TEST(GeometryLineSegmentTest, IntersectsZeroLengthSegments) {
    const double a[2] = {0.0, 0.0};
    const double b[2] = {1.0, 0.0};
    const double c[2] = {2.0, 1.0};
    const double above[2] = {1.0, 1.0};
    const SpatialIndex::LineSegment first(a, a, 2);
    const SpatialIndex::LineSegment second(b, b, 2);
    const SpatialIndex::LineSegment segment(a, b, 2);
    const SpatialIndex::LineSegment vertical(b, above, 2);
    const SpatialIndex::Region box(b, c, 2);

    EXPECT_FALSE(first.intersectsShape(box));
    EXPECT_TRUE(second.intersectsShape(box));
    EXPECT_FALSE(first.intersectsShape(second));
    EXPECT_TRUE(first.intersectsShape(SpatialIndex::LineSegment(a, a, 2)));
    EXPECT_FALSE(first.intersectsShape(vertical));
    EXPECT_TRUE(vertical.intersectsShape(second));
    EXPECT_TRUE(first.intersectsShape(segment));
    EXPECT_TRUE(segment.intersectsShape(second));
}
