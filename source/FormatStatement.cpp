// Copyright 2026 Steven Stallion
// SPDX-License-Identifier: MIT

#include "FormatPrinter.h"
#include "SyntaxHelper.h"
#include "TokenHelper.h"
#include "slang/format/Style.h"

#include <cstddef>
#include <optional>
#include <string_view>

#include <slang/syntax/AllSyntax.h>
#include <slang/syntax/SyntaxKind.h>
#include <slang/syntax/SyntaxNode.h>

using namespace std::literals;
using namespace slang;
using namespace slang::format;
using namespace slang::parsing;
using namespace slang::syntax;

namespace slang::format {

void FormatPrinter::handle(const BlockStatementSyntax& block) {
    if (block.label != nullptr) {
        block.label->visit(*this);
    }

    visitDefault(block.attributes);

    emitToken(block.begin);
    if (block.blockName != nullptr) {
        block.blockName->visit(*this);
    }

    const bool breakAfterBegin = style.BreakAfterBegin && !block.items.empty() &&
                                 !hasLeadingNewline(block.items.front()->getFirstToken());
    const bool breakBeforeEnd = style.BreakBeforeEnd && !hasLeadingNewline(block.end);

    depth++;
    bool firstItem{true};
    for (auto* item : block.items) {
        if ((firstItem && breakAfterBegin) || (!firstItem && style.OneStatementPerLine)) {
            breakBefore(item->getFirstToken());
        }

        firstItem = false;
        nextIsPrimary = true;
        item->visit(*this);
    }

    nextIsPrimary = true;
    emitEndTokenTrivia(block.end);

    depth--;
    if (breakBeforeEnd) {
        breakBefore(block.end);
    }
    nextIsPrimary = true;
    emitToken(block.end);
    if (block.endBlockName != nullptr) {
        block.endBlockName->visit(*this);
    }
}

void FormatPrinter::handle(const CaseStatementSyntax& caseStmt) {
    if (caseStmt.label != nullptr) {
        caseStmt.label->visit(*this);
    }

    visitDefault(caseStmt.attributes);

    emitToken(caseStmt.uniqueOrPriority);
    emitToken(caseStmt.caseKeyword);

    normalizeSpaceBefore(caseStmt.openParen, style.SpaceBeforeParens.ControlStatements, true);

    emitToken(caseStmt.openParen);
    caseStmt.expr->visit(*this);
    emitToken(caseStmt.closeParen);

    if (caseStmt.matchesOrInside && !caseStmt.matchesOrInside.isMissing()) {
        normalizeSpaceBefore(caseStmt.matchesOrInside, style.SpaceAfterParens.ControlStatements,
                             true);
    }

    emitToken(caseStmt.matchesOrInside);

    visitMembers(caseStmt.items, caseStmt.endcase, nullptr, true);
}

void FormatPrinter::handle(const ConcurrentAssertionStatementSyntax& stmt) {
    if (stmt.label != nullptr) {
        stmt.label->visit(*this);

        placeBody(stmt,
                  stmt.attributes.empty() ? stmt.keyword : stmt.attributes[0]->getFirstToken(),
                  {.when = style.BreakAfterAssertionLabel && formatEnabled ? BodyBreak::Always
                                                                           : BodyBreak::Never});
    }

    visitDefault(stmt.attributes);

    emitToken(stmt.keyword);
    emitToken(stmt.propertyOrSequence);
    emitToken(stmt.openParen);
    stmt.propertySpec->visit(*this);
    emitToken(stmt.closeParen);

    if (stmt.action->statement != nullptr) {
        visitActionStatement(*stmt.action->statement);
    }

    if (stmt.action->elseClause != nullptr) {
        if (stmt.action->statement != nullptr) {
            breakBeforeElse(*stmt.action->statement, stmt.action->elseClause->elseKeyword);
        }

        nextIsPrimary = true;
        emitToken(stmt.action->elseClause->elseKeyword);
        visitActionStatement(*stmt.action->elseClause->clause);
    }
}

void FormatPrinter::handle(const ConditionalStatementSyntax& stmt) {
    if (stmt.label != nullptr) {
        stmt.label->visit(*this);
    }

    visitDefault(stmt.attributes);

    emitToken(stmt.uniqueOrPriority);
    emitToken(stmt.ifKeyword);

    normalizeSpaceBefore(stmt.openParen, style.SpaceBeforeParens.ControlStatements, true);

    emitToken(stmt.openParen);
    stmt.predicate->visit(*this);
    emitToken(stmt.closeParen);

    normalizeSpaceBefore(stmt.statement->getFirstToken(), style.SpaceAfterParens.ControlStatements,
                         true);

    placeBody(*stmt.statement, controlBodyPlacement(style.BreakAfterIf, *stmt.statement));

    visitBody(*stmt.statement);

    if (stmt.elseClause != nullptr) {
        if (!BlockStatementSyntax::isKind(stmt.statement->kind)) {
            breakBeforeOneStatementPerLine(stmt.elseClause->elseKeyword);
        }

        breakBeforeElse(*stmt.statement, stmt.elseClause->elseKeyword);

        nextIsPrimary = true;
        emitToken(stmt.elseClause->elseKeyword);

        auto& clause = *stmt.elseClause->clause;
        if (clause.kind == SyntaxKind::ConditionalStatement) {
            clause.visit(*this);
        }
        else {
            placeBody(clause, controlBodyPlacement(style.BreakAfterIf, clause));

            visitBody(clause.as<StatementSyntax>());
        }
    }
}

void FormatPrinter::handle(const DefaultCaseItemSyntax& item) {
    nextIsPrimary = true;
    emitToken(item.defaultKeyword);

    normalizeSpaceBefore(item.colon, style.SpaceBeforeCaseColon, false);

    emitToken(item.colon);

    normalizeSpaceBefore(item.clause->getFirstToken(), style.SpaceAfterCaseColon, false);

    visitCaseItemClause(*item.clause);
}

void FormatPrinter::handle(const DefaultRsCaseItemSyntax& item) {
    emitToken(item.defaultKeyword);

    ensureSingleSpace();

    emitToken(item.colon);

    ensureSpace();

    item.item->visit(*this);
    emitToken(item.semi);
}

void FormatPrinter::handle(const DoWhileStatementSyntax& loop) {
    if (loop.label != nullptr) {
        loop.label->visit(*this);
    }

    visitDefault(loop.attributes);

    emitToken(loop.doKeyword);

    // A body kept on the header's line keeps the condition on its line if the source does, or
    // joins it unless the line breaks are preserved, so the condition has to fit as well.
    const bool preserve = style.BreakAfterLoop == BodyBreakStyle::Preserve;
    auto conditionFits = true;
    std::size_t condition = 0;
    if (!preserve || !hasLeadingNewline(loop.whileKeyword)) {
        const auto exprWidth = printedWidth(*loop.expr);
        conditionFits = exprWidth.has_value();
        condition = " while();"sv.size() + exprWidth.value_or(0);
        if (style.SpaceBeforeParens.ControlStatements) {
            condition++;
        }
        if (style.SpacesInParens) {
            condition += 2;
        }
    }

    auto placement = controlBodyPlacement(style.BreakAfterLoop, *loop.statement, condition);
    if (!conditionFits && placement.when == BodyBreak::IfNeeded) {
        placement.when = BodyBreak::Always;
    }

    const bool bareBody = isBareBody(*loop.statement);
    const bool breakBody = placeBody(*loop.statement, placement);

    visitBody(*loop.statement);

    if (bareBody) {
        if (breakBody) {
            breakBeforeOneStatementPerLine(loop.whileKeyword);
        }
        else if (placement.mayJoin) {
            joinBefore(loop.whileKeyword);
        }

        nextIsPrimary = true;
    }

    emitToken(loop.whileKeyword);

    normalizeSpaceBefore(loop.openParen, style.SpaceBeforeParens.ControlStatements, true);

    emitToken(loop.openParen);
    loop.expr->visit(*this);
    emitToken(loop.closeParen);
    emitToken(loop.semi);
}

void FormatPrinter::handle(const ForLoopStatementSyntax& loop) {
    if (loop.label != nullptr) {
        loop.label->visit(*this);
    }

    visitDefault(loop.attributes);

    emitToken(loop.forKeyword);

    normalizeSpaceBefore(loop.openParen, style.SpaceBeforeParens.ControlStatements, true);

    emitToken(loop.openParen);
    visitDefault(loop.initializers);

    emitToken(loop.semi1);
    if (loop.stopExpr != nullptr) {
        loop.stopExpr->visit(*this);
    }

    emitToken(loop.semi2);
    visitDefault(loop.steps);

    emitToken(loop.closeParen);

    normalizeSpaceBefore(loop.statement->getFirstToken(), style.SpaceAfterParens.ControlStatements,
                         true);

    placeBody(*loop.statement, controlBodyPlacement(style.BreakAfterLoop, *loop.statement));

    visitBody(*loop.statement);
}

void FormatPrinter::handle(const ForeachLoopStatementSyntax& loop) {
    if (loop.label != nullptr) {
        loop.label->visit(*this);
    }

    visitDefault(loop.attributes);

    emitToken(loop.keyword);

    normalizeSpaceBefore(loop.loopList->openParen, style.SpaceBeforeParens.ControlStatements, true);

    loop.loopList->visit(*this);

    normalizeSpaceBefore(loop.statement->getFirstToken(), style.SpaceAfterParens.ControlStatements,
                         true);

    placeBody(*loop.statement, controlBodyPlacement(style.BreakAfterLoop, *loop.statement));

    visitBody(*loop.statement);
}

void FormatPrinter::handle(const ForeverStatementSyntax& loop) {
    if (loop.label != nullptr) {
        loop.label->visit(*this);
    }

    visitDefault(loop.attributes);

    emitToken(loop.foreverKeyword);

    placeBody(*loop.statement, controlBodyPlacement(style.BreakAfterLoop, *loop.statement));

    visitBody(*loop.statement);
}

void FormatPrinter::handle(const ImmediateAssertionStatementSyntax& stmt) {
    auto hasElse = stmt.action->elseClause != nullptr;

    if (stmt.label != nullptr) {
        stmt.label->visit(*this);

        placeBody(stmt,
                  stmt.attributes.empty() ? stmt.keyword : stmt.attributes[0]->getFirstToken(),
                  {.when = style.BreakAfterAssertionLabel && formatEnabled && hasElse
                               ? BodyBreak::Always
                               : BodyBreak::Never});
    }

    visitDefault(stmt.attributes);

    emitToken(stmt.keyword);
    if (stmt.delay != nullptr) {
        stmt.delay->visit(*this);
        ensureSpace();
    }
    stmt.expr->visit(*this);

    if (stmt.action->statement != nullptr) {
        visitActionStatement(*stmt.action->statement);
    }

    if (hasElse) {
        if (stmt.action->statement != nullptr) {
            breakBeforeElse(*stmt.action->statement, stmt.action->elseClause->elseKeyword);
        }

        nextIsPrimary = true;
        emitToken(stmt.action->elseClause->elseKeyword);
        visitActionStatement(*stmt.action->elseClause->clause);
    }
}

void FormatPrinter::handle(const LoopStatementSyntax& loop) {
    if (loop.label != nullptr) {
        loop.label->visit(*this);
    }

    visitDefault(loop.attributes);

    emitToken(loop.repeatOrWhile);

    normalizeSpaceBefore(loop.openParen, style.SpaceBeforeParens.ControlStatements, true);

    emitToken(loop.openParen);
    loop.expr->visit(*this);
    emitToken(loop.closeParen);

    normalizeSpaceBefore(loop.statement->getFirstToken(), style.SpaceAfterParens.ControlStatements,
                         true);

    placeBody(*loop.statement, controlBodyPlacement(style.BreakAfterLoop, *loop.statement));

    visitBody(*loop.statement);
}

void FormatPrinter::handle(const NamedBlockClauseSyntax& clause) {
    ensureSpace();
    emitToken(clause.colon);
    ensureSpace();
    emitToken(clause.name);
}

void FormatPrinter::handle(const NamedLabelSyntax& label) {
    emitToken(label.name);
    ensureSpace();
    emitToken(label.colon);
}

void FormatPrinter::handle(const ProductionSyntax& prod) {
    if (prod.dataType != nullptr) {
        prod.dataType->visit(*this);
    }

    emitToken(prod.name);

    if (prod.portList != nullptr) {
        prod.portList->visit(*this);
    }

    ensureSingleSpace();

    emitToken(prod.colon);

    ensureSpace();

    visitDefault(prod.rules);

    emitToken(prod.semi);
}

void FormatPrinter::handle(const RandCaseItemSyntax& item) {
    item.expr->visit(*this);

    normalizeSpaceBefore(item.colon, style.SpaceBeforeCaseColon, false);

    emitToken(item.colon);

    normalizeSpaceBefore(item.statement->getFirstToken(), style.SpaceAfterCaseColon, false);

    visitCaseItemClause(*item.statement);
}

void FormatPrinter::handle(const RandCaseStatementSyntax& stmt) {
    if (stmt.label != nullptr) {
        stmt.label->visit(*this);
    }

    visitDefault(stmt.attributes);

    emitToken(stmt.randCase);

    visitMembers(stmt.items, stmt.endCase, nullptr);
}

void FormatPrinter::handle(const RandSequenceStatementSyntax& stmt) {
    if (stmt.label != nullptr) {
        stmt.label->visit(*this);
    }

    visitDefault(stmt.attributes);

    emitToken(stmt.randsequence);
    emitToken(stmt.openParen);
    emitToken(stmt.firstProduction);
    emitToken(stmt.closeParen);

    visitMembers(stmt.productions, stmt.endsequence, nullptr);
}

void FormatPrinter::handle(const RsCaseSyntax& c) {
    emitToken(c.keyword);
    emitToken(c.openParen);
    c.expr->visit(*this);
    emitToken(c.closeParen);

    depth++;
    for (auto* item : c.items) {
        if (formatEnabled && !hasLeadingNewline(item->getFirstToken())) {
            forceNewline();
        }
        nextIsPrimary = true;
        item->visit(*this);
    }

    if (formatEnabled && !hasLeadingNewline(c.endcase)) {
        forceNewline();
    }
    nextIsPrimary = true;
    emitEndTokenTrivia(c.endcase);

    depth--;
    nextIsPrimary = true;
    emitToken(c.endcase);
}

void FormatPrinter::handle(const StandardCaseItemSyntax& item) {
    nextIsPrimary = true;

    visitDefault(item.expressions);

    normalizeSpaceBefore(item.colon, style.SpaceBeforeCaseColon, false);

    emitToken(item.colon);

    normalizeSpaceBefore(item.clause->getFirstToken(), style.SpaceAfterCaseColon, false);

    visitCaseItemClause(*item.clause);
}

void FormatPrinter::handle(const StandardRsCaseItemSyntax& item) {
    visitDefault(item.expressions);

    ensureSingleSpace();

    emitToken(item.colon);

    ensureSpace();

    item.item->visit(*this);
    emitToken(item.semi);
}

void FormatPrinter::handle(const TimingControlStatementSyntax& tcs) {
    if (tcs.label != nullptr) {
        tcs.label->visit(*this);
    }

    visitDefault(tcs.attributes);

    tcs.timingControl->visit(*this);

    if (isEventControl(*tcs.timingControl) && !output.empty() && output.back() == ')') {
        normalizeSpaceBefore(tcs.statement->getFirstToken(), style.SpaceAfterParens.EventControls,
                             true);
    }

    placeBody(*tcs.statement,
              preservingBodyPlacement(style.BreakAfterTimingControl, *tcs.statement));
    visitBody(*tcs.statement);
}

void FormatPrinter::handle(const WaitStatementSyntax& stmt) {
    if (stmt.label != nullptr) {
        stmt.label->visit(*this);
    }

    visitDefault(stmt.attributes);

    emitToken(stmt.wait);
    emitToken(stmt.openParen);
    stmt.expr->visit(*this);
    emitToken(stmt.closeParen);

    placeBody(*stmt.statement,
              preservingBodyPlacement(style.BreakAfterTimingControl, *stmt.statement));
    visitBody(*stmt.statement);
}

bool FormatPrinter::isBareBody(const SyntaxNode& body) {
    return !BlockStatementSyntax::isKind(body.kind) && body.kind != SyntaxKind::EmptyStatement;
}

BodyPlacement FormatPrinter::controlBodyPlacement(BodyBreakStyle brkStyle, const SyntaxNode& body,
                                                  std::size_t trailing) const {
    // A block is placed by BreakBeforeBegin, and an empty statement stays on the header's line.
    if (!isBareBody(body)) {
        return {};
    }

    switch (brkStyle) {
        case BodyBreakStyle::Always:
            return {.when = BodyBreak::Always};
        case BodyBreakStyle::IfNeeded:
            return {.when = BodyBreak::IfNeeded, .mayJoin = true, .trailing = trailing};
        case BodyBreakStyle::Never:
            return {.when = BodyBreak::Never, .mayJoin = true};
        case BodyBreakStyle::Preserve:
            break;
    }

    // The source line break is kept; a body on the header's line stays there if
    // CompactControlStatements allows it and it fits.
    if (!style.OneStatementPerLine) {
        return {};
    }

    if (style.CompactControlStatements) {
        return {.when = BodyBreak::IfNeeded, .trailing = trailing};
    }

    return {.when = BodyBreak::Always};
}

BodyPlacement FormatPrinter::preservingBodyPlacement(BodyBreakStyle brkStyle,
                                                     const SyntaxNode& body) const {
    // With the line breaks preserved, the body is placed as written, without
    // CompactControlStatements.
    if (brkStyle == BodyBreakStyle::Preserve) {
        return {};
    }

    return controlBodyPlacement(brkStyle, body);
}

void FormatPrinter::visitActionStatement(const SyntaxNode& stmt) {
    if (BlockStatementSyntax::isKind(stmt.kind)) {
        breakBeforeBlock(stmt.getFirstToken());
        stmt.visit(*this);
        return;
    }

    // With the line breaks preserved, an action on the next line keeps its continuation
    // indentation.
    if (style.BreakAfterAssertionAction == BodyBreakStyle::Preserve) {
        stmt.visit(*this);
        return;
    }

    placeBody(stmt, preservingBodyPlacement(style.BreakAfterAssertionAction, stmt));
    visitBody(stmt.as<StatementSyntax>());
}

void FormatPrinter::visitCaseItemClause(const SyntaxNode& clause) {
    // A block lines up with the case item, whether it starts a line or not.
    if (BlockStatementSyntax::isKind(clause.kind) || clause.kind == SyntaxKind::GenerateBlock) {
        breakBeforeBlock(clause.getFirstToken());
        nextIsPrimary = true;
        clause.visit(*this);
        return;
    }

    // The clause is on the next line if a line break is inserted before it, or if the source line
    // break before it is kept.
    const auto firstToken = clause.getFirstToken();
    const auto placement = preservingBodyPlacement(style.BreakAfterCaseLabel, clause);
    const bool joined = placement.mayJoin && canJoinBefore(firstToken);
    const bool nextLine = placeBody(clause, placement) ||
                          (firstToken && hasLeadingNewline(firstToken) && !joined);
    if (!StatementSyntax::isKind(clause.kind) || clause.kind == SyntaxKind::EmptyStatement) {
        // A clause on its own line, such as a generate block, starts at the indentation of the case
        // item.
        if (nextLine) {
            nextIsPrimary = true;
        }

        clause.visit(*this);
    }
    else if (!nextLine || style.IndentCaseItem) {
        visitBody(clause.as<StatementSyntax>());
    }
    else {
        nextIsPrimary = true;
        clause.visit(*this);
    }
}

} // namespace slang::format
