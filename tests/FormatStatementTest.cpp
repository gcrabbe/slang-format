// Copyright 2026 Steven Stallion
// SPDX-License-Identifier: MIT

#include "slang/format/Format.h"
#include "slang/format/Style.h"
#include "slang/format/styles/Default.h"
#include "slang/util/Dedent.h"

#include <gtest/gtest.h>

using namespace slang::format;
using slang::dedent;

TEST(BreakAfterAssertionAction, Always) {
    auto style = getDefaultStyle();
    style.BreakAfterAssertionAction = BodyBreakStyle::Always;

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        initial begin
        assert (myfunc(a, b))
        count1 = count + 1;
        else
        $error("failed");
        end
        endmodule
    )"), style), dedent(R"(
        module foo;
          initial begin
            assert (myfunc(a, b))
              count1 = count + 1;
            else
              $error("failed");
          end
        endmodule
    )"));
    // clang-format on
}

TEST(BreakAfterAssertionAction, IfNeeded) {
    const auto style = getDefaultStyle();

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        initial begin
        assert (myfunc(a, b))
        count1 = count + 1;
        else
        $error("failed");
        end
        endmodule
    )"), style), dedent(R"(
        module foo;
          initial begin
            assert (myfunc(a, b)) count1 = count + 1;
            else $error("failed");
          end
        endmodule
    )"));
    // clang-format on
}

TEST(BreakAfterAssertionAction, IfNeededConcurrent) {
    const auto style = getDefaultStyle();

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        assert property (p)
        count1 = count + 1;
        else
        $error("failed");
        endmodule
    )"), style), dedent(R"(
        module foo;
          assert property (p) count1 = count + 1;
          else $error("failed");
        endmodule
    )"));
    // clang-format on
}

TEST(BreakAfterAssertionAction, IfNeededExceedsColumnLimit) {
    const auto style = getDefaultStyle();

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        initial begin
        assert (f) else $error("assertion failed: some_signal_name=%0d other_signal_name=%0d", some_signal_name, other);
        end
        endmodule
    )"), style), dedent(R"(
        module foo;
          initial begin
            assert (f) else
              $error("assertion failed: some_signal_name=%0d other_signal_name=%0d", some_signal_name,
                     other);
          end
        endmodule
    )"));
    // clang-format on
}

TEST(BreakAfterAssertionAction, IfNeededKeepsBlock) {
    const auto style = getDefaultStyle();

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        always @(posedge clk)
        assert (req1 || req2)
        else begin
        t = $time;
        end
        endmodule
    )"), style), dedent(R"(
        module foo;
          always @(posedge clk)
            assert (req1 || req2)
            else begin
              t = $time;
            end
        endmodule
    )"));
    // clang-format on
}

TEST(BreakAfterAssertionAction, IfNeededKeepsComment) {
    const auto style = getDefaultStyle();

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        initial begin
        assert (f) // c
        $info("passed");
        else
        // d
        $error("failed");
        end
        endmodule
    )"), style), dedent(R"(
        module foo;
          initial begin
            assert (f)  // c
              $info("passed");
            else
              // d
              $error("failed");
          end
        endmodule
    )"));
    // clang-format on
}

TEST(BreakAfterAssertionAction, Never) {
    auto style = getDefaultStyle();
    style.BreakAfterAssertionAction = BodyBreakStyle::Never;

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        initial begin
        assert (f)
        else
        $error("assertion failed: some_signal_name=%0d other_signal_name=%0d", some_signal_name, other);
        end
        endmodule
    )"), style), dedent(R"(
        module foo;
          initial begin
            assert (f)
            else $error("assertion failed: some_signal_name=%0d other_signal_name=%0d", some_signal_name,
                        other);
          end
        endmodule
    )"));
    // clang-format on
}

TEST(BreakAfterAssertionAction, Preserve) {
    auto style = getDefaultStyle();
    style.BreakAfterAssertionAction = BodyBreakStyle::Preserve;

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        initial begin
        assert (myfunc(a, b))
        count1 = count + 1;
        else
        $error("failed");
        end
        endmodule
    )"), style), dedent(R"(
        module foo;
          initial begin
            assert (myfunc(a, b))
                count1 = count + 1;
            else
                $error("failed");
          end
        endmodule
    )"));
    // clang-format on
}

TEST(BreakAfterAssertionLabel, Comment) {
    const auto style = getDefaultStyle();

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        a1: /* c */ assert property (p);
        initial begin
        b1: /* d */ assert (x) else $error();
        end
        endmodule
    )"), style), dedent(R"(
        module foo;
          a1 :  /* c */
          assert property (p);
          initial begin
            b1 :  /* d */
            assert (x) else $error();
          end
        endmodule
    )"));
    // clang-format on
}

TEST(BreakAfterAssertionLabel, ConcurrentAssertion) {
    const auto style = getDefaultStyle();

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        a1: assert property (p);
        endmodule
    )"), style), dedent(R"(
        module foo;
          a1 :
          assert property (p);
        endmodule
    )"));
    // clang-format on
}

TEST(BreakAfterAssertionLabel, Disabled) {
    auto style = getDefaultStyle();
    style.BreakAfterAssertionLabel = false;

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        a1: assert property (p);
        endmodule
    )"), style), dedent(R"(
        module foo;
          a1 : assert property (p);
        endmodule
    )"));
    // clang-format on
}

TEST(BreakAfterAssertionLabel, ImmediateAssertionWithElse) {
    const auto style = getDefaultStyle();

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        initial begin
        a1: assert (x) else $error("e");
        end
        endmodule
    )"), style), dedent(R"(
        module foo;
          initial begin
            a1 :
            assert (x) else $error("e");
          end
        endmodule
    )"));
    // clang-format on
}

TEST(BreakAfterAssertionLabel, KeepsBreak) {
    const auto style = getDefaultStyle();

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        a1:
        assert property (p);
        initial begin
        b1:
        assert (x) else $error();
        end
        endmodule
    )"), style), dedent(R"(
        module foo;
          a1 :
          assert property (p);
          initial begin
            b1 :
            assert (x) else $error();
          end
        endmodule
    )"));
    // clang-format on
}

TEST(BreakAfterBegin, Comments) {
    const auto style = getDefaultStyle();

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
          initial begin /* a */ x = 1; end
        endmodule
    )"), style), dedent(R"(
        module foo;
          initial begin  /* a */
            x = 1;
          end
        endmodule
    )"));
    // clang-format on
}

TEST(BreakAfterBegin, Disabled) {
    auto style = getDefaultStyle();
    style.BreakAfterBegin = false;
    style.BreakBeforeEnd = false;

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        always_comb begin x = 1; end
        endmodule
    )"), style), dedent(R"(
        module foo;
          always_comb begin x = 1; end
        endmodule
    )"));
    // clang-format on
}

TEST(BreakAfterBegin, FormatOff) {
    const auto style = getDefaultStyle();

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
          // slang-format off
          initial begin x = 1; y = 2; end
          // slang-format on
        endmodule
    )"), style), dedent(R"(
        module foo;
          // slang-format off
          initial begin x = 1; y = 2; end
          // slang-format on
        endmodule
    )"));
    // clang-format on
}

TEST(BreakAfterBegin, Inserts) {
    auto style = getDefaultStyle();
    style.BreakAfterBegin = true;
    style.BreakBeforeEnd = false;

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        always_comb begin x = 1; end
        endmodule
    )"), style), dedent(R"(
        module foo;
          always_comb begin
            x = 1; end
        endmodule
    )"));
    // clang-format on
}

TEST(BreakAfterBegin, Nested) {
    auto style = getDefaultStyle();
    style.BreakAfterBegin = true;

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        always_comb begin if (a) begin x = 1; end end
        endmodule
    )"), style), dedent(R"(
        module foo;
          always_comb begin
            if (a) begin
              x = 1;
            end
          end
        endmodule
    )"));
    // clang-format on
}

TEST(BreakAfterBegin, PreservesNewlines) {
    auto style = getDefaultStyle();
    style.BreakAfterBegin = true;

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        always_comb begin
        x = 1;
        end
        endmodule
    )"), style), dedent(R"(
        module foo;
          always_comb begin
            x = 1;
          end
        endmodule
    )"));
    // clang-format on
}

TEST(BreakAfterCaseLabel, Always) {
    auto style = getDefaultStyle();
    style.BreakAfterCaseLabel = BodyBreakStyle::Always;

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        always_comb begin
        case (s)
        0:
        a = b;
        1: a = c;
        default:
        a = 0;
        endcase
        end
        endmodule
    )"), style), dedent(R"(
        module foo;
          always_comb begin
            case (s)
              0:
              a = b;
              1:
              a = c;
              default:
              a = 0;
            endcase
          end
        endmodule
    )"));
    // clang-format on
}

TEST(BreakAfterCaseLabel, IfNeeded) {
    const auto style = getDefaultStyle();

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        always_comb begin
        case (s)
        0:
        a = b;
        1: a = c;
        default:
        a = 0;
        endcase
        end
        endmodule
    )"), style), dedent(R"(
        module foo;
          always_comb begin
            case (s)
              0: a = b;
              1: a = c;
              default: a = 0;
            endcase
          end
        endmodule
    )"));
    // clang-format on
}

TEST(BreakAfterCaseLabel, IfNeededExceedsColumnLimit) {
    const auto style = getDefaultStyle();

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        always_comb begin
        case (s)
        0: a = some_function(argument_one, argument_two, argument_three, argument_four, argument_five, argument_six);
        1:
        a = b;
        endcase
        end
        endmodule
    )"), style), dedent(R"(
        module foo;
          always_comb begin
            case (s)
              0:
              a = some_function(argument_one, argument_two, argument_three, argument_four, argument_five,
                                argument_six);
              1: a = b;
            endcase
          end
        endmodule
    )"));
    // clang-format on
}

TEST(BreakAfterCaseLabel, IfNeededGenerate) {
    const auto style = getDefaultStyle();

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        case (P)
        0:
        assign q = 1;
        default: assign q = 0;
        endcase
        endmodule
    )"), style), dedent(R"(
        module foo;
          case (P)
            0: assign q = 1;
            default: assign q = 0;
          endcase
        endmodule
    )"));
    // clang-format on
}

TEST(BreakAfterCaseLabel, IfNeededIndentCaseItem) {
    auto style = getDefaultStyle();
    style.IndentCaseItem = true;

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        always_comb begin
        case (s)
        0:
        a = b;
        1: // c
        a = c;
        endcase
        end
        endmodule
    )"), style), dedent(R"(
        module foo;
          always_comb begin
            case (s)
              0: a = b;
              1:  // c
                a = c;
            endcase
          end
        endmodule
    )"));
    // clang-format on
}

TEST(BreakAfterCaseLabel, IfNeededKeepsBlock) {
    const auto style = getDefaultStyle();

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        always_comb begin
        case (s)
        0:
        begin
        a = b;
        end
        1: begin
        a = c;
        end
        endcase
        end
        endmodule
    )"), style), dedent(R"(
        module foo;
          always_comb begin
            case (s)
              0:
              begin
                a = b;
              end
              1: begin
                a = c;
              end
            endcase
          end
        endmodule
    )"));
    // clang-format on
}

TEST(BreakAfterCaseLabel, IfNeededKeepsComment) {
    const auto style = getDefaultStyle();

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        always_comb begin
        case (s)
        0: // c
        a = b;
        1:
        // d
        a = c;
        endcase
        end
        endmodule
    )"), style), dedent(R"(
        module foo;
          always_comb begin
            case (s)
              0:  // c
              a = b;
              1:
              // d
              a = c;
            endcase
          end
        endmodule
    )"));
    // clang-format on
}

TEST(BreakAfterCaseLabel, IfNeededKeepsDirective) {
    const auto style = getDefaultStyle();

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        always_comb begin
        case (s)
        0:
        `ifdef A
        a = b;
        `endif
        endcase
        end
        endmodule
    )"), style), dedent(R"(
        module foo;
          always_comb begin
            case (s)
              0:
        `ifdef A
              a = b;
        `endif
            endcase
          end
        endmodule
    )"));
    // clang-format on
}

TEST(BreakAfterCaseLabel, IfNeededRandCase) {
    const auto style = getDefaultStyle();

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        initial begin
        randcase
        1:
        a = b;
        2: a = c;
        endcase
        end
        endmodule
    )"), style), dedent(R"(
        module foo;
          initial begin
            randcase
              1: a = b;
              2: a = c;
            endcase
          end
        endmodule
    )"));
    // clang-format on
}

TEST(BreakAfterCaseLabel, Never) {
    auto style = getDefaultStyle();
    style.BreakAfterCaseLabel = BodyBreakStyle::Never;

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        always_comb begin
        case (s)
        0:
        a = some_function(argument_one, argument_two, argument_three, argument_four, argument_five, argument_six);
        1: a = c;
        default:
        a = 0;
        endcase
        end
        endmodule
    )"), style), dedent(R"(
        module foo;
          always_comb begin
            case (s)
              0: a = some_function(argument_one, argument_two, argument_three, argument_four,
                                   argument_five, argument_six);
              1: a = c;
              default: a = 0;
            endcase
          end
        endmodule
    )"));
    // clang-format on
}

TEST(BreakAfterCaseLabel, Preserve) {
    auto style = getDefaultStyle();
    style.BreakAfterCaseLabel = BodyBreakStyle::Preserve;

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        always_comb begin
        case (s)
        0:
        a = b;
        1: a = c;
        default:
        a = 0;
        endcase
        end
        endmodule
    )"), style), dedent(R"(
        module foo;
          always_comb begin
            case (s)
              0:
              a = b;
              1: a = c;
              default:
              a = 0;
            endcase
          end
        endmodule
    )"));
    // clang-format on
}

TEST(BreakAfterIf, Always) {
    auto style = getDefaultStyle();
    style.BreakAfterIf = BodyBreakStyle::Always;

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        initial begin
        if (a) x = 1;
        else x = 2;
        end
        endmodule
    )"), style), dedent(R"(
        module foo;
          initial begin
            if (a)
              x = 1;
            else
              x = 2;
          end
        endmodule
    )"));
    // clang-format on
}

TEST(BreakAfterIf, IfNeeded) {
    const auto style = getDefaultStyle();

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        initial begin
        if (a)
        x = 1;
        else if (b)
        x = 2;
        else
        x = 3;
        end
        endmodule
    )"), style), dedent(R"(
        module foo;
          initial begin
            if (a) x = 1;
            else if (b) x = 2;
            else x = 3;
          end
        endmodule
    )"));
    // clang-format on
}

TEST(BreakAfterIf, IfNeededExceedsColumnLimit) {
    auto style = getDefaultStyle();
    style.ColumnLimit = 40; // NOLINT

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        initial begin
        if (a) x = bbbbbbbbbbbbbbbbbbbb + cccccccccc;
        end
        endmodule
    )"), style), dedent(R"(
        module foo;
          initial begin
            if (a)
              x = bbbbbbbbbbbbbbbbbbbb + cccccccccc;
          end
        endmodule
    )"));
    // clang-format on
}

TEST(BreakAfterIf, IfNeededKeepsBlock) {
    const auto style = getDefaultStyle();

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        initial begin
        if (a)
        begin
        x = 1;
        end
        end
        endmodule
    )"), style), dedent(R"(
        module foo;
          initial begin
            if (a)
            begin
              x = 1;
            end
          end
        endmodule
    )"));
    // clang-format on
}

TEST(BreakAfterIf, IfNeededKeepsComment) {
    const auto style = getDefaultStyle();

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        initial begin
        if (a) // c
        x = 1;
        if (b)
        // d
        x = 2;
        end
        endmodule
    )"), style), dedent(R"(
        module foo;
          initial begin
            if (a)  // c
              x = 1;
            if (b)
              // d
              x = 2;
          end
        endmodule
    )"));
    // clang-format on
}

TEST(BreakAfterIf, IfNeededKeepsCommentInBody) {
    const auto style = getDefaultStyle();

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        initial begin
        if (a)
        x = 1; // c
        if (b)
        x = /* d */ 2;
        end
        endmodule
    )"), style), dedent(R"(
        module foo;
          initial begin
            if (a) x = 1;  // c
            if (b)
              x = /* d */ 2;
          end
        endmodule
    )"));
    // clang-format on
}

TEST(BreakAfterIf, IfNeededKeepsDirective) {
    const auto style = getDefaultStyle();

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        initial begin
        if (a)
        `ifdef A
        x = 1;
        `else
        x = 2;
        `endif
        end
        endmodule
    )"), style), dedent(R"(
        module foo;
          initial begin
            if (a)
        `ifdef A
              x = 1;
        `else
              x = 2;
        `endif
          end
        endmodule
    )"));
    // clang-format on
}

TEST(BreakAfterIf, IfNeededKeepsFormatOff) {
    const auto style = getDefaultStyle();

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        initial begin
        if (a)
        // slang-format off
        x   =   1;
        // slang-format on
        end
        endmodule
    )"), style), dedent(R"(
        module foo;
          initial begin
            if (a)
              // slang-format off
        x   =   1;
        // slang-format on
          end
        endmodule
    )"));
    // clang-format on
}

TEST(BreakAfterIf, IfNeededKeepsMacro) {
    const auto style = getDefaultStyle();

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        `define SET x = 1;
        module foo;
        initial begin
        if (a)
        `SET
        end
        endmodule
    )"), style), dedent(R"(
        `define SET x = 1;
        module foo;
          initial begin
            if (a)
              `SET
          end
        endmodule
    )"));
    // clang-format on
}

TEST(BreakAfterIf, IfNeededNested) {
    const auto style = getDefaultStyle();

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        initial begin
        if (a)
        if (b)
        x = 1;
        end
        endmodule
    )"), style), dedent(R"(
        module foo;
          initial begin
            if (a) if (b) x = 1;
          end
        endmodule
    )"));
    // clang-format on
}

TEST(BreakAfterIf, InsertBeginEnd) {
    auto style = getDefaultStyle();
    style.InsertBeginEnd.ControlStatements = true;
    style.InsertBeginEnd.Enabled = true;

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        initial begin
        if (a)
        x = 1;
        else
        x = 2;
        if (b) y = 1;
        end
        endmodule
    )"), style), dedent(R"(
        module foo;
          initial begin
            if (a) begin
              x = 1;
            end
            else begin
              x = 2;
            end
            if (b) begin
              y = 1;
            end
          end
        endmodule
    )"));
    // clang-format on
}

TEST(BreakAfterIf, Never) {
    auto style = getDefaultStyle();
    style.BreakAfterIf = BodyBreakStyle::Never;
    style.ColumnLimit = 40; // NOLINT

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        initial begin
        if (a)
        x = 1;
        if (a)
        x = bbbbbbbbbbbbbbbbbbbb + cccccccccc;
        end
        endmodule
    )"), style), dedent(R"(
        module foo;
          initial begin
            if (a) x = 1;
            if (a) x = bbbbbbbbbbbbbbbbbbbb + cccccccccc;
          end
        endmodule
    )"));
    // clang-format on
}

TEST(BreakAfterIf, Preserve) {
    auto style = getDefaultStyle();
    style.BreakAfterIf = BodyBreakStyle::Preserve;

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        initial begin
        if (a)
        x = 1;
        if (b) y = 1;
        end
        endmodule
    )"), style), dedent(R"(
        module foo;
          initial begin
            if (a)
              x = 1;
            if (b) y = 1;
          end
        endmodule
    )"));
    // clang-format on
}

TEST(BreakAfterLoop, Always) {
    auto style = getDefaultStyle();
    style.BreakAfterLoop = BodyBreakStyle::Always;

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        initial begin
        for (int i = 0; i < 4; i++) x = i;
        do x++; while (x < 3);
        end
        endmodule
    )"), style), dedent(R"(
        module foo;
          initial begin
            for (int i = 0; i < 4; i++)
              x = i;
            do
              x++;
            while (x < 3);
          end
        endmodule
    )"));
    // clang-format on
}

TEST(BreakAfterLoop, IfNeeded) {
    const auto style = getDefaultStyle();

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        initial begin
        for (int i = 0; i < 4; i++)
        x = i;
        foreach (q[i])
        q[i] = 0;
        forever
        #1 t = ~t;
        repeat (3)
        x++;
        while (c)
        c--;
        end
        endmodule
    )"), style), dedent(R"(
        module foo;
          initial begin
            for (int i = 0; i < 4; i++) x = i;
            foreach (q[i]) q[i] = 0;
            forever #1 t = ~t;
            repeat (3) x++;
            while (c) c--;
          end
        endmodule
    )"));
    // clang-format on
}

TEST(BreakAfterLoop, IfNeededDo) {
    const auto style = getDefaultStyle();

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        initial begin
        do
        x++;
        while (x < 3);
        end
        endmodule
    )"), style), dedent(R"(
        module foo;
          initial begin
            do x++; while (x < 3);
          end
        endmodule
    )"));
    // clang-format on
}

TEST(BreakAfterLoop, IfNeededDoExceedsColumnLimit) {
    auto style = getDefaultStyle();
    style.ColumnLimit = 40; // NOLINT

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        initial begin
        do
        xxxxxxxxxxxxxxx++;
        while (xxxxxxxxxxxxxxx < 3);
        end
        endmodule
    )"), style), dedent(R"(
        module foo;
          initial begin
            do
              xxxxxxxxxxxxxxx++;
            while (xxxxxxxxxxxxxxx < 3);
          end
        endmodule
    )"));
    // clang-format on
}

TEST(BreakAfterLoop, IfNeededEmptyBody) {
    const auto style = getDefaultStyle();

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        initial begin
        repeat (3)
        @(posedge clk);
        while (c);
        end
        endmodule
    )"), style), dedent(R"(
        module foo;
          initial begin
            repeat (3) @(posedge clk);
            while (c);
          end
        endmodule
    )"));
    // clang-format on
}

TEST(BreakAfterLoop, IfNeededExceedsColumnLimit) {
    auto style = getDefaultStyle();
    style.ColumnLimit = 40; // NOLINT

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        initial begin
        for (int i = 0; i < 4; i++)
        xxxxxxxxx = i;
        end
        endmodule
    )"), style), dedent(R"(
        module foo;
          initial begin
            for (int i = 0; i < 4; i++)
              xxxxxxxxx = i;
          end
        endmodule
    )"));
    // clang-format on
}

TEST(BreakAfterLoop, Never) {
    auto style = getDefaultStyle();
    style.BreakAfterLoop = BodyBreakStyle::Never;

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        initial begin
        while (c)
        c--;
        do
        x++;
        while (x < 3);
        end
        endmodule
    )"), style), dedent(R"(
        module foo;
          initial begin
            while (c) c--;
            do x++; while (x < 3);
          end
        endmodule
    )"));
    // clang-format on
}

TEST(BreakAfterLoop, Preserve) {
    auto style = getDefaultStyle();
    style.BreakAfterLoop = BodyBreakStyle::Preserve;

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        initial begin
        while (c)
        c--;
        do
        x++;
        while (x < 3);
        end
        endmodule
    )"), style), dedent(R"(
        module foo;
          initial begin
            while (c)
              c--;
            do
              x++;
            while (x < 3);
          end
        endmodule
    )"));
    // clang-format on
}

TEST(BreakAfterTimingControl, Always) {
    auto style = getDefaultStyle();
    style.BreakAfterTimingControl = BodyBreakStyle::Always;

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        initial begin
        @(posedge clk) x = 1;
        #5 y = 1;
        wait (f) z = 1;
        end
        endmodule
    )"), style), dedent(R"(
        module foo;
          initial begin
            @(posedge clk)
              x = 1;
            #5
              y = 1;
            wait (f)
              z = 1;
          end
        endmodule
    )"));
    // clang-format on
}

TEST(BreakAfterTimingControl, IfNeeded) {
    const auto style = getDefaultStyle();

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        initial begin
        @(posedge clk)
        x = 1;
        #5
        y = 1;
        wait (f)
        z = 1;
        end
        endmodule
    )"), style), dedent(R"(
        module foo;
          initial begin
            @(posedge clk) x = 1;
            #5 y = 1;
            wait (f) z = 1;
          end
        endmodule
    )"));
    // clang-format on
}

TEST(BreakAfterTimingControl, IfNeededEmptyBody) {
    const auto style = getDefaultStyle();

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        initial begin
        @(posedge clk);
        wait (f);
        end
        endmodule
    )"), style), dedent(R"(
        module foo;
          initial begin
            @(posedge clk);
            wait (f);
          end
        endmodule
    )"));
    // clang-format on
}

TEST(BreakAfterTimingControl, IfNeededExceedsColumnLimit) {
    auto style = getDefaultStyle();
    style.ColumnLimit = 40; // NOLINT

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        initial begin
        @(posedge clk)
        xxxxxxxxxxxxxx = yyyyyyyyyy;
        end
        endmodule
    )"), style), dedent(R"(
        module foo;
          initial begin
            @(posedge clk)
              xxxxxxxxxxxxxx = yyyyyyyyyy;
          end
        endmodule
    )"));
    // clang-format on
}

TEST(BreakAfterTimingControl, IfNeededKeepsComment) {
    const auto style = getDefaultStyle();

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        initial begin
        @(posedge clk) // c
        x = 1;
        end
        endmodule
    )"), style), dedent(R"(
        module foo;
          initial begin
            @(posedge clk)  // c
              x = 1;
          end
        endmodule
    )"));
    // clang-format on
}

TEST(BreakAfterTimingControl, Never) {
    auto style = getDefaultStyle();
    style.BreakAfterTimingControl = BodyBreakStyle::Never;

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        initial begin
        @(posedge clk)
        x = 1;
        wait (f)
        z = 1;
        end
        endmodule
    )"), style), dedent(R"(
        module foo;
          initial begin
            @(posedge clk) x = 1;
            wait (f) z = 1;
          end
        endmodule
    )"));
    // clang-format on
}

TEST(BreakAfterTimingControl, Preserve) {
    auto style = getDefaultStyle();
    style.BreakAfterTimingControl = BodyBreakStyle::Preserve;

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        initial begin
        @(posedge clk)
        x = 1;
        #5 y = 1;
        end
        endmodule
    )"), style), dedent(R"(
        module foo;
          initial begin
            @(posedge clk)
              x = 1;
            #5 y = 1;
          end
        endmodule
    )"));
    // clang-format on
}

TEST(BreakBeforeBegin, AttachAfterCaseItem) {
    auto style = getDefaultStyle();
    style.BreakBeforeBegin = KeywordBreakStyle::Attach;

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        always_comb
        case (sel)
        1'b0:
        begin
        y = a;
        end
        default:
        begin
        y = b;
        end
        endcase
        endmodule
    )"), style), dedent(R"(
        module foo;
          always_comb
            case (sel)
              1'b0: begin
                y = a;
              end
              default: begin
                y = b;
              end
            endcase
        endmodule
    )"));
    // clang-format on
}

TEST(BreakBeforeBegin, AttachAfterConditional) {
    auto style = getDefaultStyle();
    style.BreakBeforeBegin = KeywordBreakStyle::Attach;

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        always_comb begin
        if (sel)
        begin
        y = a;
        end
        else
        begin
        y = b;
        end
        end
        endmodule
    )"), style), dedent(R"(
        module foo;
          always_comb begin
            if (sel) begin
              y = a;
            end
            else begin
              y = b;
            end
          end
        endmodule
    )"));
    // clang-format on
}

TEST(BreakBeforeBegin, AttachAfterLoop) {
    auto style = getDefaultStyle();
    style.BreakBeforeBegin = KeywordBreakStyle::Attach;

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        initial begin
        for (int i = 0; i < 4; i++)
        begin
        a[i] = 0;
        end
        while (b)
        begin
        b--;
        end
        end
        endmodule
    )"), style), dedent(R"(
        module foo;
          initial begin
            for (int i = 0; i < 4; i++) begin
              a[i] = 0;
            end
            while (b) begin
              b--;
            end
          end
        endmodule
    )"));
    // clang-format on
}

TEST(BreakBeforeBegin, AttachAfterProcedure) {
    auto style = getDefaultStyle();
    style.BreakBeforeBegin = KeywordBreakStyle::Attach;

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        always_ff @(posedge clk)
        begin
        q <= d;
        end
        initial
        fork
        a = 1;
        join
        endmodule
    )"), style), dedent(R"(
        module foo;
          always_ff @(posedge clk) begin
            q <= d;
          end
          initial fork
            a = 1;
          join
        endmodule
    )"));
    // clang-format on
}

TEST(BreakBeforeBegin, AttachAfterWait) {
    auto style = getDefaultStyle();
    style.BreakBeforeBegin = KeywordBreakStyle::Attach;

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        initial
        wait (done)
        begin
        x = 1;
        end
        endmodule
    )"), style), dedent(R"(
        module foo;
          initial
            wait (done) begin
              x = 1;
            end
        endmodule
    )"));
    // clang-format on
}

TEST(BreakBeforeBegin, AttachAssertionAction) {
    auto style = getDefaultStyle();
    style.BreakBeforeBegin = KeywordBreakStyle::Attach;

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        initial begin
        assert (a)
        begin
        end
        else
        begin
        end
        end
        endmodule
    )"), style), dedent(R"(
        module foo;
          initial begin
            assert (a) begin
            end
            else begin
            end
          end
        endmodule
    )"));
    // clang-format on
}

TEST(BreakBeforeBegin, AttachGenerateBlock) {
    auto style = getDefaultStyle();
    style.BreakBeforeBegin = KeywordBreakStyle::Attach;

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        if (P)
        begin : g1
        end
        else
        begin : g2
        end
        for (genvar i = 0; i < 2; i++)
        begin : g3
        end
        case (P)
        0:
        begin : g4
        end
        endcase
        endmodule
    )"), style), dedent(R"(
        module foo;
          if (P) begin : g1
          end
          else begin : g2
          end
          for (genvar i = 0; i < 2; i++) begin : g3
          end
          case (P)
            0: begin : g4
            end
          endcase
        endmodule
    )"));
    // clang-format on
}

TEST(BreakBeforeBegin, AttachKeepsComment) {
    auto style = getDefaultStyle();
    style.BreakBeforeBegin = KeywordBreakStyle::Attach;

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        always_comb begin
        if (a) // comment
        begin
        end
        if (b)
        /* comment */ begin
        end
        end
        endmodule
    )"), style), dedent(R"(
        module foo;
          always_comb begin
            if (a)  // comment
            begin
            end
            if (b)
            /* comment */ begin
            end
          end
        endmodule
    )"));
    // clang-format on
}

TEST(BreakBeforeBegin, AttachKeepsDirective) {
    auto style = getDefaultStyle();
    style.BreakBeforeBegin = KeywordBreakStyle::Attach;

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        always_comb
        `ifdef X
        begin
        end
        `endif
        endmodule
    )"), style), dedent(R"(
        module foo;
          always_comb
        `ifdef X
          begin
          end
        `endif
        endmodule
    )"));
    // clang-format on
}

TEST(BreakBeforeBegin, AttachKeepsFormatOff) {
    auto style = getDefaultStyle();
    style.BreakBeforeBegin = KeywordBreakStyle::Attach;

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        // slang-format off
        always_comb
        begin
        end
        // slang-format on
        endmodule
    )"), style), dedent(R"(
        module foo;
          // slang-format off
        always_comb
        begin
        end
        // slang-format on
        endmodule
    )"));
    // clang-format on
}

TEST(BreakBeforeBegin, AttachKeepsMacro) {
    auto style = getDefaultStyle();
    style.BreakBeforeBegin = KeywordBreakStyle::Attach;

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        `define BODY begin end
        module foo;
        always_comb
        `BODY
        endmodule
    )"), style), dedent(R"(
        `define BODY begin end
        module foo;
          always_comb
          `BODY
        endmodule
    )"));
    // clang-format on
}

TEST(BreakBeforeBegin, AttachLabeledBlock) {
    auto style = getDefaultStyle();
    style.BreakBeforeBegin = KeywordBreakStyle::Attach;

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        always_comb
        if (a)
        g: begin
        x = 1;
        end
        endmodule
    )"), style), dedent(R"(
        module foo;
          always_comb
            if (a) g : begin
              x = 1;
            end
        endmodule
    )"));
    // clang-format on
}

TEST(BreakBeforeBegin, AttachOverridesBreakAfterAlways) {
    auto style = getDefaultStyle();
    style.BreakAfterAlways = BodyBreakStyle::Always;
    style.BreakBeforeBegin = KeywordBreakStyle::Attach;

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        always_comb begin y = a; end
        endmodule
    )"), style), dedent(R"(
        module foo;
          always_comb begin
            y = a;
          end
        endmodule
    )"));
    // clang-format on
}

TEST(BreakBeforeBegin, AttachPastColumnLimit) {
    auto style = getDefaultStyle();
    style.BreakBeforeBegin = KeywordBreakStyle::Attach;
    style.ColumnLimit = 30; // NOLINT

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        always_comb
        if (first_condition && second_condition)
        begin
        end
        endmodule
    )"), style), dedent(R"(
        module foo;
          always_comb
            if (first_condition && second_condition) begin
            end
        endmodule
    )"));
    // clang-format on
}

TEST(BreakBeforeBegin, AttachRemovesEmptyLines) {
    auto style = getDefaultStyle();
    style.BreakBeforeBegin = KeywordBreakStyle::Attach;

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        always_comb

        begin
        end
        endmodule
    )"), style), dedent(R"(
        module foo;
          always_comb begin
          end
        endmodule
    )"));
    // clang-format on
}

TEST(BreakBeforeBegin, AttachSpaceAfterParens) {
    auto style = getDefaultStyle();
    style.BreakBeforeBegin = KeywordBreakStyle::Attach;
    style.SpaceAfterParens.ControlStatements = false;

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        always_comb
        if (a)
        begin
        end
        endmodule
    )"), style), dedent(R"(
        module foo;
          always_comb
            if (a)begin
            end
        endmodule
    )"));
    // clang-format on
}

TEST(BreakBeforeBegin, Break) {
    auto style = getDefaultStyle();
    style.BreakBeforeBegin = KeywordBreakStyle::Break;

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        always_comb begin
        if (sel) begin
        y = a;
        end
        else begin
        y = b;
        end
        end
        if (P) begin : g
        end
        endmodule
    )"), style), dedent(R"(
        module foo;
          always_comb
          begin
            if (sel)
            begin
              y = a;
            end
            else
            begin
              y = b;
            end
          end
          if (P)
          begin : g
          end
        endmodule
    )"));
    // clang-format on
}

TEST(BreakBeforeBegin, BreakAfterWait) {
    auto style = getDefaultStyle();
    style.BreakBeforeBegin = KeywordBreakStyle::Break;

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        initial
        wait (done) begin
        x = 1;
        end
        endmodule
    )"), style), dedent(R"(
        module foo;
          initial
            wait (done)
            begin
              x = 1;
            end
        endmodule
    )"));
    // clang-format on
}

TEST(BreakBeforeBegin, BreakKeepsComment) {
    auto style = getDefaultStyle();
    style.BreakBeforeBegin = KeywordBreakStyle::Break;

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        always_comb /* comment */ begin
        end
        endmodule
    )"), style), dedent(R"(
        module foo;
          always_comb  /* comment */
          begin
          end
        endmodule
    )"));
    // clang-format on
}

TEST(BreakBeforeBegin, BreakLabeledBlock) {
    auto style = getDefaultStyle();
    style.BreakBeforeBegin = KeywordBreakStyle::Break;

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        always_comb
        if (a) g: begin
        x = 1;
        end
        endmodule
    )"), style), dedent(R"(
        module foo;
          always_comb
            if (a)
            g : begin
              x = 1;
            end
        endmodule
    )"));
    // clang-format on
}

TEST(BreakBeforeBegin, Preserve) {
    const auto style = getDefaultStyle();

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        always_comb
        begin
        if (sel) begin
        y = a;
        end
        end
        endmodule
    )"), style), dedent(R"(
        module foo;
          always_comb
          begin
            if (sel) begin
              y = a;
            end
          end
        endmodule
    )"));
    // clang-format on
}

TEST(BreakBeforeElse, AttachAfterBlock) {
    auto style = getDefaultStyle();
    style.BreakBeforeElse = KeywordBreakStyle::Attach;

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        initial begin
        if (a) begin
        x = 1;
        end
        else if (b) begin
        x = 2;
        end
        else begin
        x = 3;
        end
        if (c) fork
        y = 1;
        join
        else y = 2;
        end
        endmodule
    )"), style), dedent(R"(
        module foo;
          initial begin
            if (a) begin
              x = 1;
            end else if (b) begin
              x = 2;
            end else begin
              x = 3;
            end
            if (c) fork
              y = 1;
            join else y = 2;
          end
        endmodule
    )"));
    // clang-format on
}

TEST(BreakBeforeElse, AttachAfterLabeledEnd) {
    auto style = getDefaultStyle();
    style.BreakBeforeElse = KeywordBreakStyle::Attach;

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        if (P) begin : g_a
        end : g_a
        else begin : g_b
        end : g_b
        endmodule
    )"), style), dedent(R"(
        module foo;
          if (P) begin : g_a
          end : g_a else begin : g_b
          end : g_b
        endmodule
    )"));
    // clang-format on
}

TEST(BreakBeforeElse, AttachAssertionAction) {
    auto style = getDefaultStyle();
    style.BreakBeforeElse = KeywordBreakStyle::Attach;

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        initial begin
        assert (a) begin
        end
        else $error("a");
        end
        assert property (p) begin
        end
        else $error("p");
        endmodule
    )"), style), dedent(R"(
        module foo;
          initial begin
            assert (a) begin
            end else $error("a");
          end
          assert property (p) begin
          end else $error("p");
        endmodule
    )"));
    // clang-format on
}

TEST(BreakBeforeElse, AttachGenerateBlock) {
    auto style = getDefaultStyle();
    style.BreakBeforeElse = KeywordBreakStyle::Attach;

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        if (P) begin : g1
        end
        else if (Q) begin : g2
        end
        else begin : g3
        end
        endmodule
    )"), style), dedent(R"(
        module foo;
          if (P) begin : g1
          end else if (Q) begin : g2
          end else begin : g3
          end
        endmodule
    )"));
    // clang-format on
}

TEST(BreakBeforeElse, AttachInsertBeginEnd) {
    auto style = getDefaultStyle();
    style.BreakBeforeElse = KeywordBreakStyle::Attach;
    style.InsertBeginEnd.Enabled = true;
    style.InsertBeginEnd.ControlStatements = true;

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        initial begin
        if (a) x = 1;
        else x = 2;
        end
        endmodule
    )"), style), dedent(R"(
        module foo;
          initial begin
            if (a) begin
              x = 1;
            end else begin
              x = 2;
            end
          end
        endmodule
    )"));
    // clang-format on
}

TEST(BreakBeforeElse, AttachKeepsComment) {
    auto style = getDefaultStyle();
    style.BreakBeforeElse = KeywordBreakStyle::Attach;

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        initial begin
        if (a) begin
        end // comment
        else x = 1;
        if (b) begin
        end
        /* comment */ else x = 2;
        end
        endmodule
    )"), style), dedent(R"(
        module foo;
          initial begin
            if (a) begin
            end  // comment
            else x = 1;
            if (b) begin
            end
            /* comment */ else x = 2;
          end
        endmodule
    )"));
    // clang-format on
}

TEST(BreakBeforeElse, AttachKeepsDirective) {
    auto style = getDefaultStyle();
    style.BreakBeforeElse = KeywordBreakStyle::Attach;

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        initial begin
        if (a) begin
        end
        `ifdef X
        else x = 1;
        `endif
        end
        endmodule
    )"), style), dedent(R"(
        module foo;
          initial begin
            if (a) begin
            end
        `ifdef X
            else x = 1;
        `endif
          end
        endmodule
    )"));
    // clang-format on
}

TEST(BreakBeforeElse, AttachKeepsFormatOff) {
    auto style = getDefaultStyle();
    style.BreakBeforeElse = KeywordBreakStyle::Attach;

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        // slang-format off
        if (P) begin
        end
        else begin
        end
        // slang-format on
        endmodule
    )"), style), dedent(R"(
        module foo;
          // slang-format off
        if (P) begin
        end
        else begin
        end
        // slang-format on
        endmodule
    )"));
    // clang-format on
}

TEST(BreakBeforeElse, AttachOnlyAfterBlock) {
    auto style = getDefaultStyle();
    style.BreakBeforeElse = KeywordBreakStyle::Attach;

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        initial begin
        if (a) x = 1;
        else x = 2;
        end
        endmodule
    )"), style), dedent(R"(
        module foo;
          initial begin
            if (a) x = 1;
            else x = 2;
          end
        endmodule
    )"));
    // clang-format on
}

TEST(BreakBeforeElse, Break) {
    auto style = getDefaultStyle();
    style.BreakBeforeElse = KeywordBreakStyle::Break;

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        initial begin
        if (a) begin
        x = 1;
        end else if (b) begin
        x = 2;
        end else begin
        x = 3;
        end
        assert (c) begin
        end else $error("c");
        end
        if (P) begin : g1
        end : g1 else begin : g2
        end : g2
        assert property (p) begin
        end else $error("p");
        endmodule
    )"), style), dedent(R"(
        module foo;
          initial begin
            if (a) begin
              x = 1;
            end
            else if (b) begin
              x = 2;
            end
            else begin
              x = 3;
            end
            assert (c) begin
            end
            else $error("c");
          end
          if (P) begin : g1
          end : g1
          else begin : g2
          end : g2
          assert property (p) begin
          end
          else $error("p");
        endmodule
    )"));
    // clang-format on
}

TEST(BreakBeforeElse, BreakKeepsComment) {
    auto style = getDefaultStyle();
    style.BreakBeforeElse = KeywordBreakStyle::Break;

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        initial begin
        if (a) begin
        end /* comment */ else x = 1;
        end
        endmodule
    )"), style), dedent(R"(
        module foo;
          initial begin
            if (a) begin
            end  /* comment */
            else x = 1;
          end
        endmodule
    )"));
    // clang-format on
}

TEST(BreakBeforeElse, Preserve) {
    const auto style = getDefaultStyle();

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        initial begin
        if (a) begin
        end else x = 1;
        if (b) begin
        end
        else x = 2;
        end
        endmodule
    )"), style), dedent(R"(
        module foo;
          initial begin
            if (a) begin
            end else x = 1;
            if (b) begin
            end
            else x = 2;
          end
        endmodule
    )"));
    // clang-format on
}

TEST(BreakBeforeEnd, Comments) {
    const auto style = getDefaultStyle();

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
          always_comb begin : blk x = 1; /* c */ end : blk
        endmodule
    )"), style), dedent(R"(
        module foo;
          always_comb begin : blk
            x = 1;  /* c */
          end : blk
        endmodule
    )"));
    // clang-format on
}

TEST(BreakBeforeEnd, Inserts) {
    auto style = getDefaultStyle();
    style.BreakAfterBegin = false;
    style.BreakBeforeEnd = true;

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        always_comb begin x = 1; end
        endmodule
    )"), style), dedent(R"(
        module foo;
          always_comb begin x = 1;
          end
        endmodule
    )"));
    // clang-format on
}

TEST(CaseItem, GenerateBlockOnNextLine) {
    const auto style = getDefaultStyle();

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
          case (W)
            1:
            begin : g
              assign a = b;
            end
          endcase
        endmodule
    )"), style), dedent(R"(
        module foo;
          case (W)
            1:
            begin : g
              assign a = b;
            end
          endcase
        endmodule
    )"));
    // clang-format on
}

TEST(CompactControlStatements, BlockBodies) {
    auto style = getDefaultStyle();
    style.CompactControlStatements = true;

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        always_comb if (a) begin x = 1; end else begin y = 2; end
        endmodule
    )"), style), dedent(R"(
        module foo;
          always_comb
            if (a) begin
              x = 1;
            end else begin
              y = 2;
            end
        endmodule
    )"));
    // clang-format on
}

TEST(CompactControlStatements, Disabled) {
    auto style = getDefaultStyle();
    style.CompactControlStatements = false;
    style.BreakAfterIf = BodyBreakStyle::Preserve;

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        always_comb if (a) x = 1; else y = 2;
        endmodule
    )"), style), dedent(R"(
        module foo;
          always_comb
            if (a)
              x = 1;
            else
              y = 2;
        endmodule
    )"));
    // clang-format on
}

TEST(CompactControlStatements, Do) {
    auto style = getDefaultStyle();
    style.CompactControlStatements = true;
    style.BreakAfterLoop = BodyBreakStyle::Preserve;

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        initial begin
        do x = 1; while (a);
        do y = 1;
        while (b);
        end
        endmodule
    )"), style), dedent(R"(
        module foo;
          initial begin
            do x = 1; while (a);
            do y = 1;
            while (b);
          end
        endmodule
    )"));
    // clang-format on
}

TEST(CompactControlStatements, DoConditionExceedsColumnLimit) {
    auto style = getDefaultStyle();
    style.ColumnLimit = 30; // NOLINT
    style.CompactControlStatements = true;

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        initial begin
        do x = 1; while (some_long_cond);
        end
        endmodule
    )"), style), dedent(R"(
        module foo;
          initial begin
            do
              x = 1;
            while (some_long_cond);
          end
        endmodule
    )"));
    // clang-format on
}

TEST(CompactControlStatements, DoConditionOperatorSpaces) {
    auto style = getDefaultStyle();
    style.ColumnLimit = 33; // NOLINT
    style.CompactControlStatements = true;

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        initial begin
        do x = 1; while (aa + bb < cc);
        end
        endmodule
    )"), style), dedent(R"(
        module foo;
          initial begin
            do
              x = 1;
            while (aa + bb < cc);
          end
        endmodule
    )"));
    // clang-format on
}

TEST(CompactControlStatements, ExceedsColumnLimit) {
    auto style = getDefaultStyle();
    style.BreakAfterAlways = BodyBreakStyle::Always;
    style.ColumnLimit = 30; // NOLINT
    style.CompactControlStatements = true;

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        always_comb if (some_cond) some_long_target = some_long_value;
        endmodule
    )"), style), dedent(R"(
        module foo;
          always_comb
            if (some_cond)
              some_long_target = some_long_value;
        endmodule
    )"));
    // clang-format on
}

TEST(CompactControlStatements, For) {
    auto style = getDefaultStyle();
    style.CompactControlStatements = true;

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        initial begin
        for (int i = 0; i < 2; i++) x = i;
        for (;;) y = 1;
        end
        endmodule
    )"), style), dedent(R"(
        module foo;
          initial begin
            for (int i = 0; i < 2; i++) x = i;
            for (;;) y = 1;
          end
        endmodule
    )"));
    // clang-format on
}

TEST(CompactControlStatements, If) {
    auto style = getDefaultStyle();
    style.CompactControlStatements = true;

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        always_comb if (a) x = 1;
        endmodule
    )"), style), dedent(R"(
        module foo;
          always_comb if (a) x = 1;
        endmodule
    )"));
    // clang-format on
}

TEST(CompactControlStatements, IfElse) {
    auto style = getDefaultStyle();
    style.CompactControlStatements = true;

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        always_comb if (a) x = 1; else y = 2;
        endmodule
    )"), style), dedent(R"(
        module foo;
          always_comb
            if (a) x = 1;
            else y = 2;
        endmodule
    )"));
    // clang-format on
}

TEST(CompactControlStatements, IfElseIfElse) {
    auto style = getDefaultStyle();
    style.CompactControlStatements = true;

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        always_comb if (a) x = 1; else if (b) y = 2; else z = 3;
        endmodule
    )"), style), dedent(R"(
        module foo;
          always_comb
            if (a) x = 1;
            else if (b) y = 2;
            else z = 3;
        endmodule
    )"));
    // clang-format on
}

TEST(CompactControlStatements, NoColumnLimit) {
    auto style = getDefaultStyle();
    style.ColumnLimit = 0;
    style.CompactControlStatements = true;

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        always_comb if (some_very_long_condition) some_very_long_target = some_very_long_value;
        endmodule
    )"), style), dedent(R"(
        module foo;
          always_comb if (some_very_long_condition) some_very_long_target = some_very_long_value;
        endmodule
    )"));
    // clang-format on
}

TEST(CompactControlStatements, OperatorSpaces) {
    auto style = getDefaultStyle();
    style.ColumnLimit = 20; // NOLINT
    style.CompactControlStatements = true;

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        initial begin
        if (c) x = a + b;
        end
        endmodule
    )"), style), dedent(R"(
        module foo;
          initial begin
            if (c)
              x = a + b;
          end
        endmodule
    )"));
    // clang-format on
}

TEST(CompactControlStatements, PartiallyCompacts) {
    auto style = getDefaultStyle();
    style.ColumnLimit = 30; // NOLINT
    style.CompactControlStatements = true;

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        always_comb if (a) x = 1; else some_long_target = some_long_value;
        endmodule
    )"), style), dedent(R"(
        module foo;
          always_comb
            if (a) x = 1;
            else
              some_long_target = some_long_value;
        endmodule
    )"));
    // clang-format on
}

TEST(CompactControlStatements, PreservesNewlines) {
    auto style = getDefaultStyle();
    style.CompactControlStatements = true;
    style.BreakAfterIf = BodyBreakStyle::Preserve;

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        always_comb
          if (a)
            x = 1;
          else
            y = 2;
        endmodule
    )"), style), dedent(R"(
        module foo;
          always_comb
            if (a)
              x = 1;
            else
              y = 2;
        endmodule
    )"));
    // clang-format on
}

TEST(ConcurrentAssertionStatement, Restrict) {
    const auto style = getDefaultStyle();

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
          restrict property (@(posedge clk) !$isunknown(addr_i));
        endmodule
    )"), style), dedent(R"(
        module foo;
          restrict property (@(posedge clk) !$isunknown(addr_i));
        endmodule
    )"));
    // clang-format on
}

TEST(ConditionalStatement, BareBodies) {
    const auto style = getDefaultStyle();

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        always_comb
        if (a)
        x = 1;
        else
        x = 0;
        endmodule
    )"), style), dedent(R"(
        module foo;
          always_comb
            if (a) x = 1;
            else x = 0;
        endmodule
    )"));
    // clang-format on
}

TEST(ForLoopStatement, BareBody) {
    const auto style = getDefaultStyle();

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        initial
        for (int i = 0; i < 4; i++)
        x = i;
        endmodule
    )"), style), dedent(R"(
        module foo;
          initial for (int i = 0; i < 4; i++) x = i;
        endmodule
    )"));
    // clang-format on
}

TEST(ForLoopStatement, EmptyBodyOnNextLine) {
    const auto style = getDefaultStyle();

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        initial begin
        for (int i = 0; i < 2; i++)
        ;
        end
        endmodule
    )"), style), dedent(R"(
        module foo;
          initial begin
            for (int i = 0; i < 2; i++)
              ;
          end
        endmodule
    )"));
    // clang-format on
}

TEST(IndentCaseItem, Disabled) {
    auto style = getDefaultStyle();
    style.BreakAfterCaseLabel = BodyBreakStyle::Preserve;
    style.IndentCaseItem = false;

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        always_comb
        case (x)
        2'b00:
        y = 0;
        default: y = 1;
        endcase
        endmodule
    )"), style), dedent(R"(
        module foo;
          always_comb
            case (x)
              2'b00:
              y = 0;
              default: y = 1;
            endcase
        endmodule
    )"));
    // clang-format on
}

TEST(IndentCaseItem, Enabled) {
    auto style = getDefaultStyle();
    style.BreakAfterCaseLabel = BodyBreakStyle::Preserve;
    style.IndentCaseItem = true;

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        always_comb
        case (x)
        2'b00:
        y = 0;
        default: y = 1;
        endcase
        endmodule
    )"), style), dedent(R"(
        module foo;
          always_comb
            case (x)
              2'b00:
                y = 0;
              default: y = 1;
            endcase
        endmodule
    )"));
    // clang-format on
}

TEST(IndentCaseItem, SameLineBlock) {
    auto style = getDefaultStyle();
    style.IndentCaseItem = false;

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        always_comb
        case (x)
        2'b00: begin
        y = 0;
        end
        endcase
        endmodule
    )"), style), dedent(R"(
        module foo;
          always_comb
            case (x)
              2'b00: begin
                y = 0;
              end
            endcase
        endmodule
    )"));
    // clang-format on
}

TEST(NamedBlockClause, NormalizesSpacing) {
    const auto style = getDefaultStyle();

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
          function int add(int a, int b);
            return a + b;
          endfunction:add
        endmodule
    )"), style), dedent(R"(
        module foo;
          function int add(int a, int b);
            return a + b;
          endfunction : add
        endmodule
    )"));
    // clang-format on
}

TEST(NamedLabel, BlockAfterLoopHeader) {
    const auto style = getDefaultStyle();

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        initial begin
        for (int i = 0; i < 4; i++) g: begin
        a[i] = 0;
        end
        end
        endmodule
    )"), style), dedent(R"(
        module foo;
          initial begin
            for (int i = 0; i < 4; i++) g : begin
              a[i] = 0;
            end
          end
        endmodule
    )"));
    // clang-format on
}

TEST(NamedLabel, BlockOnNextLine) {
    const auto style = getDefaultStyle();

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        initial begin
        for (int i = 0; i < 4; i++)
        g: begin
        a[i] = 0;
        end
        end
        endmodule
    )"), style), dedent(R"(
        module foo;
          initial begin
            for (int i = 0; i < 4; i++)
            g : begin
              a[i] = 0;
            end
          end
        endmodule
    )"));
    // clang-format on
}

TEST(OneStatementPerLine, BodyComments) {
    const auto style = getDefaultStyle();

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        initial begin
        if (a) /* c */ x = 1;
        for (;;) /* d */ x = 1;
        end
        endmodule
    )"), style), dedent(R"(
        module foo;
          initial begin
            if (a)  /* c */
              x = 1;
            for (;;)  /* d */
              x = 1;
          end
        endmodule
    )"));
    // clang-format on
}

TEST(OneStatementPerLine, CaseStatements) {
    const auto style = getDefaultStyle();

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo; always_comb case (sel) 0: y = a; default: y = b; endcase endmodule
    )"), style), dedent(R"(
        module foo;
          always_comb
            case (sel)
              0: y = a;
              default: y = b;
            endcase
        endmodule
    )"));
    // clang-format on
}

TEST(OneStatementPerLine, Classes) {
    const auto style = getDefaultStyle();

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        class foo; int a; function new(); endfunction endclass : foo
    )"), style), dedent(R"(
        class foo;
          int a;
          function new();
          endfunction
        endclass : foo
    )"));
    // clang-format on
}

TEST(OneStatementPerLine, Comments) {
    const auto style = getDefaultStyle();

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo; wire a; /* b */ wire c; /* d */ endmodule
    )"), style), dedent(R"(
        module foo;
          wire a;  /* b */
          wire c;  /* d */
        endmodule
    )"));
    // clang-format on
}

TEST(OneStatementPerLine, Disabled) {
    auto style = getDefaultStyle();
    style.OneStatementPerLine = false;

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
          always_comb begin
            x = 1; y = 2; z = 3;
          end
        endmodule
    )"), style), dedent(R"(
        module foo;
          always_comb begin
            x = 1; y = 2; z = 3;
          end
        endmodule
    )"));
    // clang-format on
}

TEST(OneStatementPerLine, DisabledKeepsEndKeywords) {
    auto style = getDefaultStyle();
    style.OneStatementPerLine = false;

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        package foo; typedef logic t; endpackage
    )"), style), dedent(R"(
        package foo; typedef logic t; endpackage
    )"));
    // clang-format on
}

TEST(OneStatementPerLine, ElseComments) {
    const auto style = getDefaultStyle();

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        initial begin
        if (a) x = 1; /* c */ else y = 2;
        do /* d */ x = 1; /* e */ while (a);
        end
        endmodule
    )"), style), dedent(R"(
        module foo;
          initial begin
            if (a) x = 1;  /* c */
            else y = 2;
            do  /* d */
              x = 1;  /* e */
            while (a);
          end
        endmodule
    )"));
    // clang-format on
}

TEST(OneStatementPerLine, EmptyBodies) {
    auto style = getDefaultStyle();
    style.CompactControlStatements = false;

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        initial begin
        for (int i = 0; i < 2; i++);
        do ; while (a);
        if (a);
        while (a);
        end
        endmodule
    )"), style), dedent(R"(
        module foo;
          initial begin
            for (int i = 0; i < 2; i++);
            do; while (a);
            if (a);
            while (a);
          end
        endmodule
    )"));
    // clang-format on
}

TEST(OneStatementPerLine, EmptyUnits) {
    const auto style = getDefaultStyle();

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo; endmodule
        class bar; endclass
        package baz; endpackage
    )"), style), dedent(R"(
        module foo;
        endmodule
        class bar;
        endclass
        package baz;
        endpackage
    )"));
    // clang-format on
}

TEST(OneStatementPerLine, Enabled) {
    auto style = getDefaultStyle();
    style.OneStatementPerLine = true;

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
          always_comb begin
            x = 1; y = 2; z = 3;
          end
        endmodule
    )"), style), dedent(R"(
        module foo;
          always_comb begin
            x = 1;
            y = 2;
            z = 3;
          end
        endmodule
    )"));
    // clang-format on
}

TEST(OneStatementPerLine, EndKeywords) {
    const auto style = getDefaultStyle();

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        package foo; typedef logic t; endpackage
        interface bar; logic a; endinterface
    )"), style), dedent(R"(
        package foo;
          typedef logic t;
        endpackage
        interface bar;
          logic a;
        endinterface
    )"));
    // clang-format on
}

TEST(OneStatementPerLine, Functions) {
    const auto style = getDefaultStyle();

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo; function void f(); x = 1; y = 2; endfunction task t(); #1 x = 1; endtask : t endmodule
    )"), style), dedent(R"(
        module foo;
          function void f();
            x = 1;
            y = 2;
          endfunction
          task t();
            #1 x = 1;
          endtask : t
        endmodule
    )"));
    // clang-format on
}

TEST(OneStatementPerLine, GenerateBlocks) {
    const auto style = getDefaultStyle();

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
          generate if (W > 1) begin : g1 assign a = b; assign c = d; end else begin assign a = 0; end endgenerate
          for (genvar i = 0; i < 4; i++) begin : g2 assign x[i] = y[i]; end
        endmodule
    )"), style), dedent(R"(
        module foo;
          generate
            if (W > 1) begin : g1
              assign a = b;
              assign c = d;
            end else begin
              assign a = 0;
            end
          endgenerate
          for (genvar i = 0; i < 4; i++) begin : g2
            assign x[i] = y[i];
          end
        endmodule
    )"));
    // clang-format on
}

TEST(OneStatementPerLine, GenerateCase) {
    const auto style = getDefaultStyle();

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo; case (W) 1: begin assign a = b; end default: begin : g assign a = 0; end endcase endmodule
    )"), style), dedent(R"(
        module foo;
          case (W)
            1: begin
              assign a = b;
            end
            default: begin : g
              assign a = 0;
            end
          endcase
        endmodule
    )"));
    // clang-format on
}

TEST(OneStatementPerLine, GenerateCaseKeepsLayout) {
    const auto style = getDefaultStyle();

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
          case (W)
            1: begin
              assign a = b;
            end
            default:
            begin : g
              assign a = 0;
            end
          endcase
        endmodule
    )"), style), dedent(R"(
        module foo;
          case (W)
            1: begin
              assign a = b;
            end
            default:
            begin : g
              assign a = 0;
            end
          endcase
        endmodule
    )"));
    // clang-format on
}

TEST(OneStatementPerLine, Members) {
    const auto style = getDefaultStyle();

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo; wire a; wire b;
        endmodule
    )"), style), dedent(R"(
        module foo;
          wire a;
          wire b;
        endmodule
    )"));
    // clang-format on
}

TEST(OneStatementPerLine, StatementComments) {
    const auto style = getDefaultStyle();

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
          always_comb begin x = 1; /* b */ y = 2; end
        endmodule
    )"), style), dedent(R"(
        module foo;
          always_comb begin
            x = 1;  /* b */
            y = 2;
          end
        endmodule
    )"));
    // clang-format on
}

TEST(RandSequenceStatement, CaseItems) {
    const auto style = getDefaultStyle();

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        initial begin
        randsequence (main)
        main : case (counter % 2) 0: alpha; default: beta; endcase;
        endsequence
        end
        endmodule
    )"), style), dedent(R"(
        module foo;
          initial begin
            randsequence (main)
              main : case (counter % 2)
                0 : alpha;
                default : beta;
              endcase;
            endsequence
          end
        endmodule
    )"));
    // clang-format on
}

TEST(RandSequenceStatement, Productions) {
    const auto style = getDefaultStyle();

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        initial begin
        randsequence (main)
             main : first second third;
          first    :  {$display("first");};
          second : rand join (0.5) alpha beta;
          alpha  : {$display("alpha");};
          beta   : repeat (2) alpha;
        endsequence
        end
        endmodule
    )"), style), dedent(R"(
        module foo;
          initial begin
            randsequence (main)
              main : first second third;
              first : {$display("first");};
              second : rand join (0.5) alpha beta;
              alpha : {$display("alpha");};
              beta : repeat (2) alpha;
            endsequence
          end
        endmodule
    )"));
    // clang-format on
}

TEST(SpaceAfterCaseColon, Collapses) {
    auto style = getDefaultStyle();
    style.SpaceAfterCaseColon = true;

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        always_comb
        case (x)
        2'b00:   y = 0;
        default:   y = 1;
        endcase
        endmodule
    )"), style), dedent(R"(
        module foo;
          always_comb
            case (x)
              2'b00: y = 0;
              default: y = 1;
            endcase
        endmodule
    )"));
    // clang-format on
}

TEST(SpaceAfterCaseColon, FormatOff) {
    auto style = getDefaultStyle();
    style.SpaceAfterCaseColon = true;

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
          always_comb
            // slang-format off
            case (x)
              2'b00:y = 0;
              default:y = 1;
            endcase
            // slang-format on
        endmodule
    )"), style), dedent(R"(
        module foo;
          always_comb
            // slang-format off
            case (x)
              2'b00:y = 0;
              default:y = 1;
            endcase
            // slang-format on
        endmodule
    )"));
    // clang-format on
}

TEST(SpaceAfterCaseColon, Inserts) {
    auto style = getDefaultStyle();
    style.SpaceAfterCaseColon = true;

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        always_comb
        case (x)
        2'b00:y = 0;
        default:y = 1;
        endcase
        endmodule
    )"), style), dedent(R"(
        module foo;
          always_comb
            case (x)
              2'b00: y = 0;
              default: y = 1;
            endcase
        endmodule
    )"));
    // clang-format on
}

TEST(SpaceAfterCaseColon, PreservesNewlines) {
    auto style = getDefaultStyle();
    style.BreakAfterCaseLabel = BodyBreakStyle::Preserve;
    style.SpaceAfterCaseColon = true;

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        always_comb
        case (x)
        2'b00:
        y = 0;
        default:
        y = 1;
        endcase
        endmodule
    )"), style), dedent(R"(
        module foo;
          always_comb
            case (x)
              2'b00:
              y = 0;
              default:
              y = 1;
            endcase
        endmodule
    )"));
    // clang-format on
}

TEST(SpaceAfterCaseColon, Removes) {
    auto style = getDefaultStyle();
    style.SpaceAfterCaseColon = false;

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        always_comb
        case (x)
        2'b00: y = 0;
        default: y = 1;
        endcase
        endmodule
    )"), style), dedent(R"(
        module foo;
          always_comb
            case (x)
              2'b00:y = 0;
              default:y = 1;
            endcase
        endmodule
    )"));
    // clang-format on
}

TEST(SpaceAfterParensControlStatements, Collapses) {
    auto style = getDefaultStyle();
    style.SpaceAfterParens.ControlStatements = true;

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
          initial begin
            if (a)   begin
            end

            for (int i = 0; i < 4; i++)   begin
            end

            foreach (arr[i])   begin
            end

            while (a)   begin
            end

            case (x)   matches
              default:;
            endcase
          end
        endmodule
    )"), style), dedent(R"(
        module foo;
          initial begin
            if (a) begin
            end

            for (int i = 0; i < 4; i++) begin
            end

            foreach (arr[i]) begin
            end

            while (a) begin
            end

            case (x) matches
              default:;
            endcase
          end
        endmodule
    )"));
    // clang-format on
}

TEST(SpaceAfterParensControlStatements, FormatOff) {
    const auto style = getDefaultStyle();

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
          initial begin
            // slang-format off
            if (a)begin
            end
            // slang-format on
          end
        endmodule
    )"), style), dedent(R"(
        module foo;
          initial begin
            // slang-format off
            if (a)begin
            end
            // slang-format on
          end
        endmodule
    )"));
    // clang-format on
}

TEST(SpaceAfterParensControlStatements, Inserts) {
    auto style = getDefaultStyle();
    style.SpaceAfterParens.ControlStatements = true;

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
          initial begin
            if (a)begin
            end

            for (int i = 0; i < 4; i++)begin
            end

            foreach (arr[i])begin
            end

            while (a)begin
            end

            case (x)matches
              default:;
            endcase
          end
        endmodule
    )"), style), dedent(R"(
        module foo;
          initial begin
            if (a) begin
            end

            for (int i = 0; i < 4; i++) begin
            end

            foreach (arr[i]) begin
            end

            while (a) begin
            end

            case (x) matches
              default:;
            endcase
          end
        endmodule
    )"));
    // clang-format on
}

TEST(SpaceAfterParensControlStatements, PreservesNewlines) {
    auto style = getDefaultStyle();
    style.BreakAfterIf = BodyBreakStyle::Preserve;

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
          initial begin
            if (a)
              x = 1;
          end
        endmodule
    )"), style), dedent(R"(
        module foo;
          initial begin
            if (a)
              x = 1;
          end
        endmodule
    )"));
    // clang-format on
}

TEST(SpaceAfterParensControlStatements, Removes) {
    auto style = getDefaultStyle();
    style.SpaceAfterParens.ControlStatements = false;

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
          initial begin
            if (a) begin
            end

            for (int i = 0; i < 4; i++) begin
            end

            foreach (arr[i]) begin
            end

            while (a) begin
            end

            case (x) matches
              default:;
            endcase
          end
        endmodule
    )"), style), dedent(R"(
        module foo;
          initial begin
            if (a)begin
            end

            for (int i = 0; i < 4; i++)begin
            end

            foreach (arr[i])begin
            end

            while (a)begin
            end

            case (x)matches
              default:;
            endcase
          end
        endmodule
    )"));
    // clang-format on
}

TEST(SpaceBeforeCaseColon, Collapses) {
    auto style = getDefaultStyle();
    style.SpaceBeforeCaseColon = true;

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        always_comb
        case (x)
        2'b00   : y = 0;
        default   : y = 1;
        endcase
        endmodule
    )"), style), dedent(R"(
        module foo;
          always_comb
            case (x)
              2'b00 : y = 0;
              default : y = 1;
            endcase
        endmodule
    )"));
    // clang-format on
}

TEST(SpaceBeforeCaseColon, FormatOff) {
    auto style = getDefaultStyle();
    style.SpaceBeforeCaseColon = true;

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
          always_comb
            // slang-format off
            case (x)
              2'b00:y = 0;
              default:y = 1;
            endcase
            // slang-format on
        endmodule
    )"), style), dedent(R"(
        module foo;
          always_comb
            // slang-format off
            case (x)
              2'b00:y = 0;
              default:y = 1;
            endcase
            // slang-format on
        endmodule
    )"));
    // clang-format on
}

TEST(SpaceBeforeCaseColon, Inserts) {
    auto style = getDefaultStyle();
    style.SpaceBeforeCaseColon = true;

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        always_comb
        case (x)
        2'b00: y = 0;
        default: y = 1;
        endcase
        endmodule
    )"), style), dedent(R"(
        module foo;
          always_comb
            case (x)
              2'b00 : y = 0;
              default : y = 1;
            endcase
        endmodule
    )"));
    // clang-format on
}

TEST(SpaceBeforeCaseColon, PreservesNewlines) {
    auto style = getDefaultStyle();
    style.SpaceBeforeCaseColon = true;

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        always_comb
        case (x)
        2'b00
        : y = 0;
        default
        : y = 1;
        endcase
        endmodule
    )"), style), dedent(R"(
        module foo;
          always_comb
            case (x)
              2'b00
                  : y = 0;
              default
                  : y = 1;
            endcase
        endmodule
    )"));
    // clang-format on
}

TEST(SpaceBeforeCaseColon, Removes) {
    auto style = getDefaultStyle();
    style.SpaceBeforeCaseColon = false;

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        always_comb
        case (x)
        2'b00 : y = 0;
        default : y = 1;
        endcase
        endmodule
    )"), style), dedent(R"(
        module foo;
          always_comb
            case (x)
              2'b00: y = 0;
              default: y = 1;
            endcase
        endmodule
    )"));
    // clang-format on
}

TEST(SpaceBeforeParensControlStatements, Collapses) {
    auto style = getDefaultStyle();
    style.SpaceBeforeParens.ControlStatements = true;

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
          initial begin
            if   (a) begin
            end

            for   (int i = 0; i < 4; i++) begin
            end

            foreach   (arr[i]) begin
            end

            while   (a) begin
            end

            do begin
            end while   (a);

            case   (x)
              default:;
            endcase
          end
        endmodule
    )"), style), dedent(R"(
        module foo;
          initial begin
            if (a) begin
            end

            for (int i = 0; i < 4; i++) begin
            end

            foreach (arr[i]) begin
            end

            while (a) begin
            end

            do begin
            end while (a);

            case (x)
              default:;
            endcase
          end
        endmodule
    )"));
    // clang-format on
}

TEST(SpaceBeforeParensControlStatements, FormatOff) {
    const auto style = getDefaultStyle();

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
          initial begin
            // slang-format off
            if(a)begin
            end
            // slang-format on
          end
        endmodule
    )"), style), dedent(R"(
        module foo;
          initial begin
            // slang-format off
            if(a)begin
            end
            // slang-format on
          end
        endmodule
    )"));
    // clang-format on
}

TEST(SpaceBeforeParensControlStatements, Inserts) {
    auto style = getDefaultStyle();
    style.SpaceBeforeParens.ControlStatements = true;

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
          initial begin
            if(a) begin
            end

            for(int i = 0; i < 4; i++) begin
            end

            foreach(arr[i]) begin
            end

            while(a) begin
            end

            do begin
            end while(a);

            case(x)
              default:;
            endcase
          end
        endmodule
    )"), style), dedent(R"(
        module foo;
          initial begin
            if (a) begin
            end

            for (int i = 0; i < 4; i++) begin
            end

            foreach (arr[i]) begin
            end

            while (a) begin
            end

            do begin
            end while (a);

            case (x)
              default:;
            endcase
          end
        endmodule
    )"));
    // clang-format on
}

TEST(SpaceBeforeParensControlStatements, PreservesNewlines) {
    const auto style = getDefaultStyle();

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
          initial begin
            if
            (a)begin
            end
          end
        endmodule
    )"), style), dedent(R"(
        module foo;
          initial begin
            if
                (a) begin
            end
          end
        endmodule
    )"));
    // clang-format on
}

TEST(SpaceBeforeParensControlStatements, Removes) {
    auto style = getDefaultStyle();
    style.SpaceBeforeParens.ControlStatements = false;

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
          initial begin
            if (a) begin
            end

            for (int i = 0; i < 4; i++) begin
            end

            foreach (arr[i]) begin
            end

            while (a) begin
            end

            do begin
            end while (a);

            case (x)
              default:;
            endcase
          end
        endmodule
    )"), style), dedent(R"(
        module foo;
          initial begin
            if(a) begin
            end

            for(int i = 0; i < 4; i++) begin
            end

            foreach(arr[i]) begin
            end

            while(a) begin
            end

            do begin
            end while(a);

            case(x)
              default:;
            endcase
          end
        endmodule
    )"));
    // clang-format on
}

TEST(SpaceBeforeParensControlStatements, UniqueIf) {
    const auto style = getDefaultStyle();

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
          initial begin
            unique if(a)begin
            end
          end
        endmodule
    )"), style), dedent(R"(
        module foo;
          initial begin
            unique if (a) begin
            end
          end
        endmodule
    )"));
    // clang-format on
}

TEST(WaitStatement, BareBodyOnNextLine) {
    auto style = getDefaultStyle();
    style.BreakAfterTimingControl = BodyBreakStyle::Always;

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        initial begin
        wait (a)
        b = 1;
        end
        endmodule
    )"), style), dedent(R"(
        module foo;
          initial begin
            wait (a)
              b = 1;
          end
        endmodule
    )"));
    // clang-format on
}

TEST(WaitStatement, BlockOnNextLine) {
    const auto style = getDefaultStyle();

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        initial begin
        wait (a)
        begin
        b = 1;
        end
        end
        endmodule
    )"), style), dedent(R"(
        module foo;
          initial begin
            wait (a)
            begin
              b = 1;
            end
          end
        endmodule
    )"));
    // clang-format on
}

TEST(WaitStatement, BodyOnSameLine) {
    const auto style = getDefaultStyle();

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        initial begin
        wait (a) b = 1;
        end
        endmodule
    )"), style), dedent(R"(
        module foo;
          initial begin
            wait (a) b = 1;
          end
        endmodule
    )"));
    // clang-format on
}

TEST(WaitStatement, NoBody) {
    const auto style = getDefaultStyle();

    // clang-format off
    EXPECT_EQ(reformat(dedent(R"(
        module foo;
        initial begin
        wait (a);
        end
        endmodule
    )"), style), dedent(R"(
        module foo;
          initial begin
            wait (a);
          end
        endmodule
    )"));
    // clang-format on
}
