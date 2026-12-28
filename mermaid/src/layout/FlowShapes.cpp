#include "FlowShapes.h"

#include "TextBlocks.h"

#include <algorithm>
#include <cmath>
#include <limits>

namespace StructuraSystems::Mermaid::FlowShapes {
    namespace {
        constexpr double Pi = 3.14159265358979323846;
        constexpr double Wave = 5;    ///< Height of the wavy edges of documents and flags.
        constexpr double Offset = 6;  ///< Distance of the sheets of stacked shapes.

        using Line = std::vector<Point>;

        /** Points of an elliptic arc, angles in degrees, clockwise on the screen from the positive x axis. */
        void arc(Line &line, double cx, double cy, double rx, double ry, double from, double to) {
            const int steps = std::max(2, static_cast<int>(std::abs(to - from) / 7.5));
            for (int i = 0; i <= steps; ++i) {
                const double angle = (from + (to - from) * i / steps) * Pi / 180;
                line.push_back({cx + rx * std::cos(angle), cy + ry * std::sin(angle)});
            }
        }

        Line ellipse(const Rect &r) {
            Line line;
            arc(line, r.centerX(), r.centerY(), r.Width / 2, r.Height / 2, 0, 352.5);
            return line;
        }

        Line box(const Rect &r) { return {{r.X, r.Y}, {r.right(), r.Y}, {r.right(), r.bottom()}, {r.X, r.bottom()}}; }

        Line rounded(const Rect &r, double radius) {
            radius = std::min({radius, r.Width / 2, r.Height / 2});
            Line line;
            arc(line, r.right() - radius, r.Y + radius, radius, radius, 270, 360);
            arc(line, r.right() - radius, r.bottom() - radius, radius, radius, 0, 90);
            arc(line, r.X + radius, r.bottom() - radius, radius, radius, 90, 180);
            arc(line, r.X + radius, r.Y + radius, radius, radius, 180, 270);
            return line;
        }

        /** A wave from the left to the right at the given height. */
        void wave(Line &line, double left, double right, double y, double height) {
            constexpr int Steps = 24;
            for (int i = 0; i <= Steps; ++i) {
                const double at = static_cast<double>(i) / Steps;
                line.push_back({left + (right - left) * at, y + height * std::sin(at * 2 * Pi)});
            }
        }

        Line document(const Rect &r) {
            Line line{{r.X, r.Y}, {r.right(), r.Y}};
            Line bottom;
            wave(bottom, r.X, r.right(), r.bottom() - Wave, Wave);
            line.insert(line.end(), bottom.rbegin(), bottom.rend());
            return line;
        }

        /** A curly brace over the height of the rectangle, its point towards `side` (-1 left, 1 right). */
        Line brace(double x, const Rect &r, double side) {
            const double d = 6 * side;
            const double middle = r.centerY();
            const double corner = std::min(8.0, r.Height / 4);
            return {{x - d, r.Y}, {x - d / 4, r.Y + corner / 3}, {x, r.Y + corner}, {x, middle - corner},
                    {x + d / 4, middle - corner / 3}, {x + d, middle}, {x + d / 4, middle + corner / 3},
                    {x, middle + corner}, {x, r.bottom() - corner}, {x - d / 4, r.bottom() - corner / 3},
                    {x - d, r.bottom()}};
        }

        double radiusOfCylinder(double width) { return std::min(12.0, width / 10 + 3); }
    }

    bool hasLabel(FlowShape shape) {
        switch (shape) {
            case FlowShape::SmallCircle:
            case FlowShape::FramedCircle:
            case FlowShape::Fork:
            case FlowShape::Hourglass:
            case FlowShape::Bolt:
            case FlowShape::FilledCircle:
            case FlowShape::CrossedCircle: return false;
            default: return true;
        }
    }

    bool centerPorts(FlowShape shape) {
        switch (shape) {
            case FlowShape::Circle:
            case FlowShape::DoubleCircle:
            case FlowShape::Diamond:
            case FlowShape::Ellipse:
            case FlowShape::SmallCircle:
            case FlowShape::FramedCircle:
            case FlowShape::FilledCircle:
            case FlowShape::CrossedCircle:
            case FlowShape::Hourglass:
            case FlowShape::Bolt:
            case FlowShape::Triangle:
            case FlowShape::FlippedTriangle:
            case FlowShape::Cloud: return true;
            default: return false;
        }
    }

    Size size(FlowShape shape, Size label, bool horizontal) {
        const double w = std::max(label.Width, 8.0);
        const double h = std::max(label.Height, 14.0);
        const double width = std::max(w + 30, 44.0);
        const double height = std::max(h + 20, 36.0);
        switch (shape) {
            case FlowShape::Stadium: return {width + height / 2, height};
            case FlowShape::Subroutine:
            case FlowShape::LinedRectangle: return {width + 18, height};
            case FlowShape::Cylinder:
            case FlowShape::LinedCylinder:
                return {width, height + 2 * radiusOfCylinder(width) + (shape == FlowShape::LinedCylinder ? 6 : 0)};
            case FlowShape::Circle:
            case FlowShape::DoubleCircle: {
                double diameter = std::max(std::ceil(std::hypot(w, h)) + 16, 40.0);
                if (shape == FlowShape::DoubleCircle) diameter += 10;
                return {diameter, diameter};
            }
            case FlowShape::Diamond: {
                // The text box touches the sides of the rhombus from inside.
                const double across = w / 2 + std::max(h, w / 5) + 8;
                const double down = std::max((h / 2 + 4) / (1 - (w / 2 + 4) / across), across * 0.5);
                return {std::ceil(2 * across), std::ceil(2 * down)};
            }
            case FlowShape::Ellipse: return {std::ceil(w * 1.42) + 20, std::ceil(h * 1.42) + 14};
            case FlowShape::Hexagon:
            case FlowShape::Odd: return {width + height / 2, height};
            case FlowShape::LeanRight:
            case FlowShape::LeanLeft:
            case FlowShape::Trapezoid:
            case FlowShape::InvertedTrapezoid: return {width + height * 0.7, height};
            case FlowShape::SmallCircle: return {16, 16};
            case FlowShape::FramedCircle: return {24, 24};
            case FlowShape::FilledCircle: return {16, 16};
            case FlowShape::CrossedCircle: return {40, 40};
            case FlowShape::Fork: return horizontal ? Size{10, 70} : Size{70, 10};
            case FlowShape::Hourglass: return {36, 44};
            case FlowShape::Bolt: return {34, 50};
            case FlowShape::BraceLeft:
            case FlowShape::BraceRight: return {width, height};
            case FlowShape::Braces: return {width + 12, height};
            case FlowShape::Document:
            case FlowShape::LinedDocument:
            case FlowShape::TaggedDocument:
                return {width + (shape == FlowShape::LinedDocument ? 10 : 0), height + 2 * Wave};
            case FlowShape::StackedDocument: return {width + 2 * Offset, height + 2 * Wave + 2 * Offset};
            case FlowShape::StackedRectangle: return {width + 2 * Offset, height + 2 * Offset};
            case FlowShape::Flag: return {width, height + 4 * Wave};
            case FlowShape::Delay: return {width + height / 3, height};
            case FlowShape::HorizontalCylinder: return {width + 3 * radiusOfCylinder(height), height};
            case FlowShape::CurvedTrapezoid:
            case FlowShape::BowRectangle: return {width + 24, height};
            case FlowShape::DividedRectangle: return {width, height + 8};
            case FlowShape::Triangle:
            case FlowShape::FlippedTriangle: return {std::ceil(w * 1.6) + 2 * h + 16, std::ceil(h * 2) + 30};
            case FlowShape::WindowPane: return {width + 10, height + 10};
            case FlowShape::NotchedPentagon: return {width + 10, height + 4};
            case FlowShape::SlopedRectangle: return {width, height + 12};
            case FlowShape::Cloud: return {std::ceil(w * 1.42) + 30, std::ceil(h * 1.42) + 24};
            default: return {width, height};
        }
    }

    void draw(FlowNodeLayout &node) {
        const Rect r = node.Bounds;
        const double left = r.X;
        const double top = r.Y;
        const double right = r.right();
        const double bottom = r.bottom();
        const double cx = r.centerX();
        const double cy = r.centerY();
        Point text{cx, cy};
        Line &outline = node.Outline;
        auto &lines = node.Decorations;
        switch (node.Shape) {
            case FlowShape::Rounded: outline = rounded(r, 10); break;
            case FlowShape::Stadium: outline = rounded(r, r.Height / 2); break;
            case FlowShape::Subroutine:
                outline = box(r);
                lines = {{{left + 9, top}, {left + 9, bottom}}, {{right - 9, top}, {right - 9, bottom}}};
                break;
            case FlowShape::Cylinder:
            case FlowShape::LinedCylinder: {
                const double ry = radiusOfCylinder(r.Width);
                arc(outline, cx, top + ry, r.Width / 2, ry, 180, 360);
                arc(outline, cx, bottom - ry, r.Width / 2, ry, 0, 180);
                Line cap;
                arc(cap, cx, top + ry, r.Width / 2, ry, 0, 180);
                lines.push_back(cap);
                if (node.Shape == FlowShape::LinedCylinder) {
                    for (Point &point : cap) point.Y += 6;
                    lines.push_back(cap);
                }
                text.Y += ry;
                break;
            }
            case FlowShape::Circle:
            case FlowShape::SmallCircle: outline = ellipse(r); break;
            case FlowShape::DoubleCircle: {
                outline = ellipse(r);
                Line inner = ellipse({left + 5, top + 5, r.Width - 10, r.Height - 10});
                inner.push_back(inner.front());
                lines.push_back(inner);
                break;
            }
            case FlowShape::FramedCircle:
                outline = ellipse(r);
                node.Solid.push_back(ellipse({left + 5, top + 5, r.Width - 10, r.Height - 10}));
                break;
            case FlowShape::FilledCircle:
                outline = ellipse(r);
                node.Solid.push_back(outline);
                break;
            case FlowShape::CrossedCircle: {
                outline = ellipse(r);
                const double d = r.Width / 2 * std::sqrt(0.5);
                lines = {{{cx - d, cy - d}, {cx + d, cy + d}}, {{cx - d, cy + d}, {cx + d, cy - d}}};
                break;
            }
            case FlowShape::Odd:
                outline = {{left, top}, {right, top}, {right, bottom}, {left, bottom}, {left + r.Height / 4, cy}};
                text.X += r.Height / 8;
                break;
            case FlowShape::Diamond: outline = {{cx, top}, {right, cy}, {cx, bottom}, {left, cy}}; break;
            case FlowShape::Hexagon: {
                const double d = r.Height / 4;
                outline = {{left + d, top}, {right - d, top}, {right, cy}, {right - d, bottom}, {left + d, bottom},
                           {left, cy}};
                break;
            }
            case FlowShape::LeanRight:
            case FlowShape::LeanLeft:
            case FlowShape::Trapezoid:
            case FlowShape::InvertedTrapezoid: {
                const double d = std::min(r.Height * 0.35, r.Width / 4);
                const double tl = node.Shape == FlowShape::LeanRight || node.Shape == FlowShape::Trapezoid ? d : 0;
                const double tr = node.Shape == FlowShape::LeanLeft || node.Shape == FlowShape::Trapezoid ? d : 0;
                const double br = node.Shape == FlowShape::LeanRight || node.Shape == FlowShape::InvertedTrapezoid ? d : 0;
                const double bl = node.Shape == FlowShape::LeanLeft || node.Shape == FlowShape::InvertedTrapezoid ? d : 0;
                outline = {{left + tl, top}, {right - tr, top}, {right - br, bottom}, {left + bl, bottom}};
                break;
            }
            case FlowShape::Ellipse: outline = ellipse(r); break;
            case FlowShape::Cloud: {
                // Bumps around an ellipse.
                constexpr int Bumps = 9;
                constexpr int Steps = 6;
                for (int i = 0; i < Bumps * Steps; ++i) {
                    const double angle = 2 * Pi * i / (Bumps * Steps);
                    const double bump = 0.86 + 0.14 * std::sin(Pi * (i % Steps) / Steps);
                    outline.push_back({cx + r.Width / 2 * bump * std::cos(angle),
                                       cy + r.Height / 2 * bump * std::sin(angle)});
                }
                break;
            }
            case FlowShape::Text:
                outline = box(r);
                node.Outlined = false;
                break;
            case FlowShape::NotchedRectangle:
                outline = {{left + 10, top}, {right, top}, {right, bottom}, {left, bottom}, {left, top + 10}};
                break;
            case FlowShape::LinedRectangle:
                outline = box(r);
                lines = {{{left + 9, top}, {left + 9, bottom}}};
                text.X += 4;
                break;
            case FlowShape::Fork:
                outline = box(r);
                node.Solid.push_back(outline);
                break;
            case FlowShape::Hourglass: outline = {{left, top}, {right, top}, {left, bottom}, {right, bottom}}; break;
            case FlowShape::Bolt:
                outline = {{cx + 4, top}, {left, cy + 3}, {cx - 1, cy + 3}, {cx - 4, bottom}, {right, cy - 3},
                           {cx + 1, cy - 3}};
                break;
            case FlowShape::BraceLeft:
            case FlowShape::BraceRight:
            case FlowShape::Braces:
                outline = box(r);
                node.Outlined = false;
                if (node.Shape != FlowShape::BraceRight) lines.push_back(brace(left + 6, r, -1));
                if (node.Shape != FlowShape::BraceLeft) lines.push_back(brace(right - 6, r, 1));
                break;
            case FlowShape::Document:
                outline = document(r);
                text.Y -= Wave / 2;
                break;
            case FlowShape::LinedDocument:
                outline = document(r);
                lines = {{{left + 9, top}, {left + 9, bottom - Wave}}};
                text.X += 4;
                text.Y -= Wave / 2;
                break;
            case FlowShape::TaggedDocument:
                outline = document(r);
                lines = {{{right - 14, bottom - Wave - 2}, {right, bottom - Wave - 14}}};
                text.Y -= Wave / 2;
                break;
            case FlowShape::StackedDocument:
            case FlowShape::StackedRectangle: {
                const Rect front{left, top + 2 * Offset, r.Width - 2 * Offset, r.Height - 2 * Offset};
                const auto sheet = [&](double by) {
                    const Rect moved{front.X + by, front.Y - by, front.Width, front.Height};
                    return node.Shape == FlowShape::StackedDocument ? document(moved) : box(moved);
                };
                node.Behind = {sheet(2 * Offset), sheet(Offset)};
                outline = sheet(0);
                text = {front.centerX(), front.centerY()};
                if (node.Shape == FlowShape::StackedDocument) text.Y -= Wave / 2;
                break;
            }
            case FlowShape::Delay: {
                const double rx = std::min(r.Height / 2, r.Width / 3);
                outline = {{left, top}};
                arc(outline, right - rx, cy, rx, r.Height / 2, 270, 450);
                outline.push_back({left, bottom});
                break;
            }
            case FlowShape::HorizontalCylinder: {
                const double rx = radiusOfCylinder(r.Height);
                arc(outline, right - rx, cy, rx, r.Height / 2, 270, 450);
                arc(outline, left + rx, cy, rx, r.Height / 2, 90, 270);
                Line cap;
                arc(cap, right - rx, cy, rx, r.Height / 2, 90, 270);
                lines.push_back(cap);
                text.X -= rx / 2;
                break;
            }
            case FlowShape::CurvedTrapezoid: {
                const double rx = std::min(r.Height / 2, r.Width / 4);
                outline = {{left + 14, top}};
                arc(outline, right - rx, cy, rx, r.Height / 2, 270, 450);
                outline.push_back({left + 14, bottom});
                outline.push_back({left, cy});
                break;
            }
            case FlowShape::DividedRectangle:
                outline = box(r);
                lines = {{{left, top + 8}, {right, top + 8}}};
                text.Y += 4;
                break;
            case FlowShape::Triangle:
                outline = {{cx, top}, {right, bottom}, {left, bottom}};
                text.Y = bottom - node.Label.Bounds.Height / 2 - 6;
                break;
            case FlowShape::FlippedTriangle:
                outline = {{left, top}, {right, top}, {cx, bottom}};
                text.Y = top + node.Label.Bounds.Height / 2 + 6;
                break;
            case FlowShape::WindowPane:
                outline = box(r);
                lines = {{{left, top + 10}, {right, top + 10}}, {{left + 10, top}, {left + 10, bottom}}};
                text = {cx + 5, cy + 5};
                break;
            case FlowShape::NotchedPentagon:
                outline = {{left + 10, top}, {right - 10, top}, {right, top + 10}, {right, bottom}, {left, bottom},
                           {left, top + 10}};
                break;
            case FlowShape::SlopedRectangle:
                outline = {{left, top + 12}, {right, top}, {right, bottom}, {left, bottom}};
                text.Y += 6;
                break;
            case FlowShape::Flag: {
                wave(outline, left, right, top + Wave, Wave);
                Line under;
                wave(under, left, right, bottom - Wave, Wave);
                outline.insert(outline.end(), under.rbegin(), under.rend());
                break;
            }
            case FlowShape::BowRectangle: {
                const double rx = 9;
                arc(outline, left + rx, cy, rx, r.Height / 2, 90, 270);
                arc(outline, right, cy, rx, r.Height / 2, 270, 90);
                break;
            }
            case FlowShape::TaggedRectangle:
                outline = box(r);
                lines = {{{right - 14, bottom}, {right, bottom - 14}}};
                break;
            case FlowShape::Datastore:
                outline = box(r);
                node.Outlined = false;
                lines = {{{left, top}, {right, top}}, {{left, bottom}, {right, bottom}}};
                break;
            case FlowShape::Rectangle: outline = box(r); break;
        }
        TextBlocks::move(node.Label, text.X - node.Label.Bounds.Width / 2, text.Y - node.Label.Bounds.Height / 2);
    }

    Point attach(const FlowNodeLayout &node, const Point &previous, const Point &end) {
        const Line &outline = node.Outline;
        const double dx = end.X - previous.X;
        const double dy = end.Y - previous.Y;
        const double length = std::hypot(dx, dy);
        if (outline.size() < 2 || length < 1e-6) return end;
        const double ux = dx / length;
        const double uy = dy / length;
        double best = std::numeric_limits<double>::max();
        Point nearest = end;
        double nearestDistance = std::numeric_limits<double>::max();
        for (std::size_t i = 0; i < outline.size(); ++i) {
            const Point &a = outline[i];
            const Point &b = outline[(i + 1) % outline.size()];
            const double ex = b.X - a.X;
            const double ey = b.Y - a.Y;
            const double cross = ux * ey - uy * ex;
            if (std::abs(cross) > 1e-9) {
                const double along = ((a.X - end.X) * ey - (a.Y - end.Y) * ex) / cross;
                const double on = ((a.X - end.X) * uy - (a.Y - end.Y) * ux) / cross;
                if (along >= -0.5 && on >= -1e-6 && on <= 1 + 1e-6) best = std::min(best, along);
            }
            const double squared = ex * ex + ey * ey;
            const double t = squared > 0 ? std::clamp(((end.X - a.X) * ex + (end.Y - a.Y) * ey) / squared, 0.0, 1.0) : 0.0;
            const Point candidate{a.X + t * ex, a.Y + t * ey};
            const double distance = std::hypot(candidate.X - end.X, candidate.Y - end.Y);
            if (distance < nearestDistance) {
                nearestDistance = distance;
                nearest = candidate;
            }
        }
        if (best == std::numeric_limits<double>::max()) return nearest;
        return {end.X + ux * best, end.Y + uy * best};
    }
}
