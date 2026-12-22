// Copyright 2026 Steven Stallion
// SPDX-License-Identifier: MIT

#include "Rewriter.h"
#include "SyntaxHelper.h"
#include "slang/format/Style.h"

#include <memory>
#include <span>

#include <slang/parsing/Token.h>
#include <slang/parsing/TokenKind.h>
#include <slang/syntax/AllSyntax.h>
#include <slang/syntax/SyntaxKind.h>
#include <slang/syntax/SyntaxNode.h>
#include <slang/syntax/SyntaxTree.h>
#include <slang/syntax/SyntaxVisitor.h>
#include <slang/util/SmallVector.h>

using namespace slang;
using namespace slang::syntax;
using namespace slang::format;

namespace {

/// Rewrites the syntax tree to insert begin/end around bare statement bodies.
class BeginEndInserter : public SyntaxRewriter<BeginEndInserter> {
public:
    explicit BeginEndInserter(const Style& style) : style(style) {}

    void handle(const ConditionalStatementSyntax& stmt) {
        if (style.InsertBeginEnd.ControlStatements) {
            wrapInBlock(*stmt.statement);
            if (stmt.elseClause != nullptr) {
                auto& clause = *stmt.elseClause->clause;
                if (clause.kind != SyntaxKind::ConditionalStatement) {
                    wrapInBlock(clause.as<StatementSyntax>());
                }
            }
        }

        visitDefault(stmt);
    }

    void handle(const LoopStatementSyntax& s) {
        wrapControlBody(*s.statement);
        visitDefault(s);
    }

    void handle(const ForLoopStatementSyntax& s) {
        wrapControlBody(*s.statement);
        visitDefault(s);
    }

    void handle(const ForeverStatementSyntax& s) {
        wrapControlBody(*s.statement);
        visitDefault(s);
    }

    void handle(const ForeachLoopStatementSyntax& s) {
        wrapControlBody(*s.statement);
        visitDefault(s);
    }

    void handle(const DoWhileStatementSyntax& s) {
        wrapControlBody(*s.statement);
        visitDefault(s);
    }

    void handle(const StandardCaseItemSyntax& item) {
        wrapCaseItemClause(*item.clause);
        visitDefault(item);
    }

    void handle(const DefaultCaseItemSyntax& item) {
        wrapCaseItemClause(*item.clause);
        visitDefault(item);
    }

    void handle(const ProceduralBlockSyntax& proc) {
        const bool wrapAlways = style.InsertBeginEnd.AlwaysStatements &&
                                isAlwaysBlockKind(proc.kind);
        const bool wrapInitial = style.InsertBeginEnd.InitialStatements &&
                                 isInitialBlockKind(proc.kind);
        if (wrapAlways || wrapInitial) {
            const StatementSyntax* body = proc.statement;
            if (body->kind == SyntaxKind::TimingControlStatement) {
                body = body->as<TimingControlStatementSyntax>().statement;
            }

            wrapInBlock(*body);
        }

        visitDefault(proc);
    }

private:
    const Style& style;

    void wrapInBlock(const StatementSyntax& body) {
        if (BlockStatementSyntax::isKind(body.kind)) {
            return;
        }

        auto* spaceTrivia = alloc.emplace<parsing::Trivia>(parsing::TriviaKind::Whitespace, " ");
        auto beginTok = makeToken(parsing::TokenKind::BeginKeyword, "begin",
                                  std::span<const parsing::Trivia>{spaceTrivia, 1});
        auto endTok = makeToken(parsing::TokenKind::EndKeyword, "end",
                                std::span<const parsing::Trivia>{spaceTrivia, 1});

        auto* bodyCopy = static_cast<StatementSyntax*>(deepClone(body, alloc));

        SmallVector<SyntaxNode*> itemsBuffer;
        itemsBuffer.push_back(bodyCopy);
        const SyntaxList<SyntaxNode> items(itemsBuffer.copy(alloc));

        auto& block = factory.blockStatement(SyntaxKind::SequentialBlockStatement, nullptr,
                                             SyntaxList<AttributeInstanceSyntax>(nullptr), beginTok,
                                             nullptr, items, endTok, nullptr);
        replace(body, block);
    }

    void wrapControlBody(const StatementSyntax& body) {
        if (style.InsertBeginEnd.ControlStatements) {
            wrapInBlock(body);
        }
    }

    void wrapCaseItemClause(const SyntaxNode& clause) {
        if (style.InsertBeginEnd.ControlStatements) {
            if (StatementSyntax::isKind(clause.kind) && clause.kind != SyntaxKind::EmptyStatement) {
                wrapInBlock(clause.as<StatementSyntax>());
            }
        }
    }
};

/// Rewrites event expression separators to use a consistent style.
class EventSeparatorRewriter : public SyntaxRewriter<EventSeparatorRewriter> {
public:
    explicit EventSeparatorRewriter(EventSeparatorStyle sepStyle) : sepStyle(sepStyle) {}

    void handle(const BinaryEventExpressionSyntax& expr) {
        const auto opKind = expr.operatorToken.kind;

        parsing::TokenKind targetKind{};
        std::string_view targetText;

        if (sepStyle == EventSeparatorStyle::Comma && opKind == parsing::TokenKind::OrKeyword) {
            targetKind = parsing::TokenKind::Comma;
            targetText = ",";
        }
        else if (sepStyle == EventSeparatorStyle::Or && opKind == parsing::TokenKind::Comma) {
            targetKind = parsing::TokenKind::OrKeyword;
            targetText = "or";
        }
        else {
            visitDefault(expr);
            return;
        }

        auto* newLeft = deepClone(*expr.left, alloc);
        auto* newRight = deepClone(*expr.right, alloc);

        std::span<const parsing::Trivia> trivia;
        if (targetKind == parsing::TokenKind::OrKeyword) {
            trivia = {&SingleSpace, 1};
        }

        auto newOp = makeToken(targetKind, targetText, trivia);

        auto& newExpr = factory.binaryEventExpression(*newLeft, newOp, *newRight);
        replace(expr, newExpr);
    }

private:
    EventSeparatorStyle sepStyle;
};

/// Rewrites the syntax tree to insert parentheses around timing constructs.
class ParenInserter : public SyntaxRewriter<ParenInserter> {
public:
    explicit ParenInserter(const Style& style) : style(style) {}

    void handle(const DelaySyntax& delay) {
        if (!style.InsertParens.Delays) {
            visitDefault(delay);
            return;
        }

        if (delay.delayValue->kind == SyntaxKind::ParenthesizedExpression) {
            visitDefault(delay);
            return;
        }

        auto* newValue = static_cast<ExpressionSyntax*>(deepClone(*delay.delayValue, alloc));
        auto hash = delay.hash.deepClone(alloc);
        auto openParen = makeToken(parsing::TokenKind::OpenParenthesis, "(");
        auto closeParen = makeToken(parsing::TokenKind::CloseParenthesis, ")");
        auto& parenExpr = factory.parenthesizedExpression(openParen, *newValue, closeParen);

        auto& newDelay = factory.delay(delay.kind, hash, parenExpr);
        replace(delay, newDelay);
    }

    void handle(const EventControlSyntax& ctrl) {
        if (!style.InsertParens.NamedEvents) {
            visitDefault(ctrl);
            return;
        }

        if (ctrl.eventName->kind == SyntaxKind::ParenthesizedExpression) {
            visitDefault(ctrl);
            return;
        }

        auto* nameCopy = static_cast<ExpressionSyntax*>(deepClone(*ctrl.eventName, alloc));
        auto at = ctrl.at.deepClone(alloc);
        auto openParen = makeToken(parsing::TokenKind::OpenParenthesis, "(");
        auto closeParen = makeToken(parsing::TokenKind::CloseParenthesis, ")");
        auto& parenExpr = factory.parenthesizedExpression(openParen, *nameCopy, closeParen);

        auto& newCtrl = factory.eventControl(at, parenExpr);
        replace(ctrl, newCtrl);
    }

    void handle(const EventControlWithExpressionSyntax& ctrl) {
        if (!style.InsertParens.ExpressionEvents) {
            visitDefault(ctrl);
            return;
        }

        if (ctrl.expr->kind == SyntaxKind::ParenthesizedEventExpression) {
            visitDefault(ctrl);
            return;
        }

        auto* exprCopy = static_cast<EventExpressionSyntax*>(deepClone(*ctrl.expr, alloc));
        auto at = ctrl.at.deepClone(alloc);
        auto openParen = makeToken(parsing::TokenKind::OpenParenthesis, "(");
        auto closeParen = makeToken(parsing::TokenKind::CloseParenthesis, ")");
        auto& parenExpr = factory.parenthesizedEventExpression(openParen, *exprCopy, closeParen);

        auto& newCtrl = factory.eventControlWithExpression(at, parenExpr);
        replace(ctrl, newCtrl);
    }

    void handle(const ImplicitEventControlSyntax& ctrl) {
        if (!style.InsertParens.ImplicitEvents) {
            visitDefault(ctrl);
            return;
        }

        if (ctrl.openParen) {
            visitDefault(ctrl);
            return;
        }

        auto at = ctrl.at.deepClone(alloc);
        auto star = ctrl.star.deepClone(alloc);
        auto openParen = makeToken(parsing::TokenKind::OpenParenthesis, "(");
        auto closeParen = makeToken(parsing::TokenKind::CloseParenthesis, ")");

        auto& newCtrl = factory.implicitEventControl(at, openParen, star, closeParen);
        replace(ctrl, newCtrl);
    }

private:
    const Style& style;
};

} // namespace

namespace {

template<typename Rewriter, typename... Args>
std::shared_ptr<SyntaxTree> transformUntilConverged(std::shared_ptr<SyntaxTree> tree,
                                                    const Args&... args) {
    for (;;) {
        Rewriter rewriter(args...);
        auto newTree = rewriter.transform(tree);
        if (newTree == tree) {
            break;
        }

        tree = newTree;
    }
    return tree;
}

} // namespace

namespace slang::format {

std::shared_ptr<SyntaxTree> applyBeginEndInsertion(std::shared_ptr<SyntaxTree> tree,
                                                   const Style& style) {
    if (!style.InsertBeginEnd.Enabled) {
        return tree;
    }

    return transformUntilConverged<BeginEndInserter>(tree, style);
}

std::shared_ptr<SyntaxTree> applyEventSeparator(std::shared_ptr<SyntaxTree> tree,
                                                const Style& style) {
    if (style.EventSeparator == EventSeparatorStyle::Preserve) {
        return tree;
    }

    return transformUntilConverged<EventSeparatorRewriter>(tree, style.EventSeparator);
}

std::shared_ptr<SyntaxTree> applyInsertParens(std::shared_ptr<SyntaxTree> tree,
                                              const Style& style) {
    if (!style.InsertParens.Delays && !style.InsertParens.ExpressionEvents &&
        !style.InsertParens.ImplicitEvents && !style.InsertParens.NamedEvents) {
        return tree;
    }

    return transformUntilConverged<ParenInserter>(tree, style);
}

} // namespace slang::format
