// Functions of Havok/behavior/behavior/utils/hkbCompiledExpressionSet in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "shared/hkStringMapOperations.h"

// @f4 0x141a62e30  Havok/behavior/behavior/utils/hkbCompiledExpressionSet.cpp:126
template <typename TMapOperations, typename TMapAllocator>
class hkCachedHashMap
{
public:
    hkUint64 getWithDefault(hkUint64 key, hkUint64 defaultValue) const;
};
template <typename TMapValue, typename TMapAllocator>
class hkStringMap
{
public:
    TMapValue getWithDefault(const char* key, TMapValue defaultValue) const
    {
        return static_cast<TMapValue>(m_map.getWithDefault(reinterpret_cast<hkUint64>(key), static_cast<hkUint64>(defaultValue)));
    }
private:
    hkCachedHashMap<hkStringMapOperations, TMapAllocator> m_map;
};
extern const char* OPERATORS_2;
extern const char* NUMBERS_2;

class hkbCompiledExpressionSet : public hkReferencedObject
{
public:
    struct Token
    {
        enum TokenType
        {
            TOKEN_TYPE_NONE = 0,
            TOKEN_TYPE_OPERATOR = 1,
            TOKEN_TYPE_NUMBER = 2,
            TOKEN_TYPE_VARIABLE_INDEX = 3,
            TOKEN_TYPE_OPENING_PAREN = 4,
            TOKEN_TYPE_CLOSING_PAREN = 5,
            TOKEN_TYPE_COMMA = 6,
            TOKEN_TYPE_CHARACTER_PROPERTY_INDEX = 7
        };

        enum Operator
        {
            OP_NOP = 0,
            OP_RAND01 = 1,
            OP_NOT = 2,
            OP_UNARY_MINUS = 3,
            OP_UNARY_PLUS = 4,
            OP_MUL = 14,
            OP_DIV = 15,
            OP_ADD = 16,
            OP_SUB = 17,
            OP_OR = 18,
            OP_AND = 19,
            OP_EQ = 20,
            OP_NEQ = 21,
            OP_LESS = 22,
            OP_GREATER = 23,
            OP_LEQ = 24,
            OP_GEQ = 25,
            OP_MOD = 32
        };

        Token()
        {
            m_data = 0.0f;
            m_type = TOKEN_TYPE_NONE;
            m_operator = OP_NOP;
        }

        float m_data;
        hkEnum<TokenType, hkInt8> m_type;
        hkEnum<Operator, hkInt8> m_operator;
    };

    bool addExpression(const char* expression, hkStringMap<int, hkContainerHeapAllocator>* varNameToIdMap, hkStringMap<int, hkContainerHeapAllocator>* characterPropertyNameToIdMap, hkStringBuf& errorStr);

private:
    bool getNextToken(const hkStringBuf& str, Token& token, int& currIndex, hkStringMap<int, hkContainerHeapAllocator>* varNameToIdMap, hkStringMap<int, hkContainerHeapAllocator>* characterPropertyNameToIdMap, const Token& previousToken);
    bool getNextOperatorToken(const hkStringBuf& str, Token& token, int& currIndex, const Token& previousToken);
    bool getNextNumberToken(const hkStringBuf& str, Token& token, int& currIndex);
    bool getNextFunctionOperatorToken(const hkStringBuf& str, Token& token, int& currIndex);
    bool isNextCharacterOperand(const hkStringBuf& str, int index);
    bool isTokenFunction(Token::Operator oper);
    int getPrecedence(Token::Operator oper);
    int getFunctionArgumentCount(Token::Operator oper);
    bool isOperatorLeftAssociative(Token::Operator oper);

    hkArray<Token, hkContainerHeapAllocator> m_rpn;
    hkArray<int, hkContainerHeapAllocator> m_expressionToRpnIndex;
    char m_numExpressions;
};

// @f4-second-body 0x141a657c0
bool hkbCompiledExpressionSet::isTokenFunction(Token::Operator oper)
{
    return oper == 1 || oper == 5 || oper == 6 || oper == 7 || oper == 8 || oper == 9 || oper == 10 || oper == 11 || oper == 12 ||
           oper == 13 || oper == 26 || oper == 27 || oper == 28 || oper == 29 || oper == 30 || oper == 31 || oper == 33 || oper == 34 ||
           oper == 35 || oper == 36 || oper == 37 || oper == 38 || oper == 39 || oper == 40 || oper == 41 || oper == 42 || oper == 43;
}

// @f4-second-body 0x141a657f0
int hkbCompiledExpressionSet::getPrecedence(Token::Operator oper)
{
    switch (oper)
    {
    case 1: case 5: case 6: case 7: case 8: case 9: case 10: case 11: case 12: case 13: case 26: case 27: case 28: case 29: case 30: case 31: case 33: case 34: case 35: case 36: case 37: case 38: case 39: case 40: case 41: case 42: case 43: return 6;
    case 2: case 3: case 4: return 5;
    case 14: case 15: case 32: return 4;
    case 16: case 17: return 3;
    case 18: case 19: return 2;
    case 20: case 21: case 22: case 23: case 24: case 25: return 1;
    default: return -1;
    }
}

// @f4-second-body 0x141a65890
int hkbCompiledExpressionSet::getFunctionArgumentCount(Token::Operator oper)
{
    switch (oper)
    {
    case 1: return 0;
    case 5: case 6: case 7: case 8: case 9: case 10: case 11: case 12: case 13: return 1;
    case 26: case 27: case 28: case 29: case 30: return 2;
    case 31: case 41: return 3;
    case 43: return 5;
    default: return -1;
    }
}

// @f4-second-body 0x141a65750
bool hkbCompiledExpressionSet::isOperatorLeftAssociative(Token::Operator oper)
{
    switch (oper)
    {
    case 14: case 15: case 16: case 17: case 18: case 19: case 20: case 21: case 22: case 23: case 24: case 25: case 32: return true;
    case 1: case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9: case 10: case 11: case 12: case 13: case 26: case 27: case 28: case 29: case 30: case 31: case 33: case 34: case 35: case 36: case 37: case 38: case 39: case 40: case 41: case 42: case 43: return false;
    default: return false;
    }
}

// @f4-second-body 0x141a65260
bool hkbCompiledExpressionSet::getNextOperatorToken(const hkStringBuf& str, Token& token, int& currIndex, const Token& previousToken)
{
    const char* operatorText = str.cString() + currIndex;
    switch (*operatorText)
    {
    case '!':
        if (operatorText[1] == '=')
        {
            token.m_operator = Token::OP_NEQ;
            currIndex++;
        }
        else
        {
            token.m_operator = Token::OP_NOT;
        }
        break;
    case '*':
        token.m_operator = Token::OP_MUL;
        break;
    case '/':
        token.m_operator = Token::OP_DIV;
        break;
    case '%':
        token.m_operator = Token::OP_MOD;
        break;
    case '+':
        if (previousToken.m_type == Token::TOKEN_TYPE_NONE ||
            (previousToken.m_type == Token::TOKEN_TYPE_OPERATOR &&
             (!isTokenFunction(previousToken.m_operator) || getFunctionArgumentCount(previousToken.m_operator) != 0)) ||
            previousToken.m_type == Token::TOKEN_TYPE_OPENING_PAREN || previousToken.m_type == Token::TOKEN_TYPE_COMMA)
        {
            token.m_operator = Token::OP_UNARY_PLUS;
        }
        else
        {
            token.m_operator = Token::OP_ADD;
        }
        break;
    case '-':
        if (previousToken.m_type == Token::TOKEN_TYPE_NONE ||
            (previousToken.m_type == Token::TOKEN_TYPE_OPERATOR &&
             (!isTokenFunction(previousToken.m_operator) || getFunctionArgumentCount(previousToken.m_operator) != 0)) ||
            previousToken.m_type == Token::TOKEN_TYPE_OPENING_PAREN || previousToken.m_type == Token::TOKEN_TYPE_COMMA)
        {
            token.m_operator = Token::OP_UNARY_MINUS;
        }
        else
        {
            token.m_operator = Token::OP_SUB;
        }
        break;
    case '|':
        if (operatorText[1] == '|')
        {
            token.m_operator = Token::OP_OR;
            currIndex++;
        }
        else
        {
            return false;
        }
        break;
    case '&':
        if (operatorText[1] == '&')
        {
            token.m_operator = Token::OP_AND;
            currIndex++;
        }
        else
        {
            return false;
        }
        break;
    case '=':
        if (operatorText[1] == '=')
        {
            token.m_operator = Token::OP_EQ;
            currIndex++;
        }
        else
        {
            return false;
        }
        break;
    case '<':
        if (operatorText[1] == '=')
        {
            token.m_operator = Token::OP_LEQ;
            currIndex++;
        }
        else
        {
            token.m_operator = Token::OP_LESS;
        }
        break;
    case '>':
        if (operatorText[1] == '=')
        {
            token.m_operator = Token::OP_GEQ;
            currIndex++;
        }
        else
        {
            token.m_operator = Token::OP_GREATER;
        }
        break;
    }
    token.m_type = Token::TOKEN_TYPE_OPERATOR;
    currIndex++;
    return true;
}

// @f4-second-body 0x141a64f10
bool hkbCompiledExpressionSet::getNextToken(const hkStringBuf& str, Token& token, int& currIndex, hkStringMap<int, hkContainerHeapAllocator>* varNameToIdMap, hkStringMap<int, hkContainerHeapAllocator>* characterPropertyNameToIdMap, const Token& previousToken)
{
    while (currIndex < str.getLength() && str.cString()[currIndex] == ' ')
    {
        currIndex++;
    }
    if (currIndex > str.getLength() - 1)
    {
        return false;
    }
    char currentChar[2];
    currentChar[0] = str.cString()[currIndex];
    currentChar[1] = 0;
    if (currentChar[0] == '(')
    {
        token.m_type = Token::TOKEN_TYPE_OPENING_PAREN;
        currIndex++;
    }
    else if (currentChar[0] == ')')
    {
        token.m_type = Token::TOKEN_TYPE_CLOSING_PAREN;
        currIndex++;
    }
    else if (hkString::strStr(OPERATORS_2, currentChar))
    {
        return getNextOperatorToken(str, token, currIndex, previousToken);
    }
    else if (currentChar[0] == ',')
    {
        token.m_type = Token::TOKEN_TYPE_COMMA;
        currIndex++;
    }
    else if (hkString::strStr(NUMBERS_2, currentChar))
    {
        return getNextNumberToken(str, token, currIndex);
    }
    else if (!getNextFunctionOperatorToken(str, token, currIndex))
    {
        int length = 1;
        for (int offset = 1; isNextCharacterOperand(str, currIndex + offset); offset++)
        {
            if (str.cString()[currIndex + offset] != ' ')
            {
                length = offset + 1;
            }
        }
        hkStringBuf name(str.cString() + currIndex, length);
        if (varNameToIdMap)
        {
            const int variableId = varNameToIdMap->getWithDefault(name.cString(), -1);
            if (variableId != -1)
            {
                token.m_data = static_cast<float>(variableId);
                token.m_type = Token::TOKEN_TYPE_VARIABLE_INDEX;
            }
            else
            {
                const int propertyId = characterPropertyNameToIdMap->getWithDefault(name.cString(), -1);
                if (propertyId != -1)
                {
                    token.m_type = Token::TOKEN_TYPE_CHARACTER_PROPERTY_INDEX;
                    token.m_data = static_cast<float>(propertyId);
                }
                else
                {
                    token.m_data = -1.0f;
                    hkStringBuf message;
                    message.printf("Invalid token (%s) in expression %s", name.cString(), str.cString());
                    hkError::getInstance().message(hkError::MESSAGE_WARNING, 0x6a4f2a8c, message.cString(), "Utils\\hkbCompiledExpressionSet.cpp", 0x3ab);
                    return false;
                }
            }
        }
        else
        {
            token.m_data = -1.0f;
            token.m_type = Token::TOKEN_TYPE_VARIABLE_INDEX;
        }
        currIndex += length;
    }
    return true;
}

// src: PC_PDB_2019 0x141a62e30
bool hkbCompiledExpressionSet::addExpression(const char* expression, hkStringMap<int, hkContainerHeapAllocator>* varNameToIdMap, hkStringMap<int, hkContainerHeapAllocator>* characterPropertyNameToIdMap, hkStringBuf& errorStr)
{
    const int rpnStartIndex = m_rpn.getSize();
    Token currentToken;
    Token previousToken;
    int currIndex = 0;
    hkArray<Token, hkContainerHeapAllocator> tokenStack;
    hkArray<bool, hkContainerHeapAllocator> isInsideFunctionExpression;
    isInsideFunctionExpression.pushBack(false);
    int numPendingOperands = 0;
    hkArray<bool, hkContainerHeapAllocator> decreaseExpressionOnClosingParentheses;
    bool success = false;

    while (getNextToken(expression, currentToken, currIndex, varNameToIdMap, characterPropertyNameToIdMap, previousToken))
    {
        int numCommas = 0;
        if (currentToken.m_type == Token::TOKEN_TYPE_OPENING_PAREN)
        {
            const bool isFunction = isTokenFunction(previousToken.m_operator);
            isInsideFunctionExpression.pushBack(isFunction);
            if (previousToken.m_type == Token::TOKEN_TYPE_NUMBER || previousToken.m_type == Token::TOKEN_TYPE_VARIABLE_INDEX ||
                previousToken.m_type == Token::TOKEN_TYPE_CLOSING_PAREN || previousToken.m_type == Token::TOKEN_TYPE_CHARACTER_PROPERTY_INDEX)
            {
                errorStr += "Operands cannot be adjacent in an expression.\n";
                success = false; goto error;
            }
            tokenStack.pushBack(currentToken);
            if (previousToken.m_type == Token::TOKEN_TYPE_OPERATOR)
            {
                if (!isFunction)
                {
                    decreaseExpressionOnClosingParentheses.pushBack(true);
                }
                else if (getFunctionArgumentCount(previousToken.m_operator) == 0)
                {
                    decreaseExpressionOnClosingParentheses.pushBack(false);
                }
            }
            else
            {
                decreaseExpressionOnClosingParentheses.pushBack(false);
            }
        }
        else if (currentToken.m_type == Token::TOKEN_TYPE_CLOSING_PAREN)
        {
            if (previousToken.m_type == Token::TOKEN_TYPE_OPENING_PAREN)
            {
                const Token* function = tokenStack.end() - 2;
                if (function->m_type != Token::TOKEN_TYPE_OPERATOR)
                {
                    errorStr += "Empty expressions are invalid.\n";
                    success = false; goto error;
                }
                if (getFunctionArgumentCount(function->m_operator) != 0)
                {
                    errorStr += "Incorrect number of function parameters.\n";
                    success = false; goto error;
                }
            }
            else if (previousToken.m_type == Token::TOKEN_TYPE_COMMA)
            {
                errorStr += "Invalid function expression.\n";
                success = false; goto error;
            }
            else if (previousToken.m_type == Token::TOKEN_TYPE_OPERATOR && !isTokenFunction(previousToken.m_operator))
            {
                errorStr += "An expression cannot end in an operator.\n";
                success = false; goto error;
            }

            for (;;)
            {
                if (tokenStack.getSize() <= 0)
                {
                    errorStr += "Opening parentheses should have corresponding closing parentheses.\n";
                    success = false; goto error;
                }
                Token poppedToken = tokenStack.back();
                tokenStack.popBack();
                if (poppedToken.m_type == Token::TOKEN_TYPE_OPENING_PAREN)
                {
                    break;
                }
                if (poppedToken.m_type == Token::TOKEN_TYPE_COMMA)
                {
                    numCommas++;
                }
                else
                {
                    m_rpn.pushBack(poppedToken);
                }
            }
            if (tokenStack.getSize() > 0)
            {
                Token token = tokenStack.back();
                if (isTokenFunction(token.m_operator))
                {
                    const int numArguments = getFunctionArgumentCount(token.m_operator);
                    if (numArguments != numCommas + 1 && numArguments != 0)
                    {
                        errorStr += "Incorrect number of function parameters.\n";
                        success = false; goto error;
                    }
                    tokenStack.popBack();
                    m_rpn.pushBack(token);
                }
            }
            isInsideFunctionExpression.popBack();
            if (numPendingOperands > 0 && decreaseExpressionOnClosingParentheses.back())
            {
                numPendingOperands--;
            }
            decreaseExpressionOnClosingParentheses.popBack();
        }
        else if (currentToken.m_type == Token::TOKEN_TYPE_OPERATOR)
        {
            if ((currentToken.m_operator >= Token::OP_MUL && currentToken.m_operator <= Token::OP_GEQ) || currentToken.m_operator == Token::OP_MOD)
            {
                if (previousToken.m_type == Token::TOKEN_TYPE_OPENING_PAREN || previousToken.m_type == Token::TOKEN_TYPE_COMMA ||
                    (previousToken.m_type == Token::TOKEN_TYPE_OPERATOR && previousToken.m_operator != Token::OP_RAND01) ||
                    previousToken.m_type == Token::TOKEN_TYPE_NONE)
                {
                    errorStr += "Binary operator has no left operand.\n";
                    success = false; goto error;
                }
                numPendingOperands++;
            }
            else if (isTokenFunction(currentToken.m_operator))
            {
                if (isTokenFunction(previousToken.m_operator) ||
                    previousToken.m_type == Token::TOKEN_TYPE_NUMBER || previousToken.m_type == Token::TOKEN_TYPE_VARIABLE_INDEX ||
                    previousToken.m_type == Token::TOKEN_TYPE_CLOSING_PAREN || previousToken.m_type == Token::TOKEN_TYPE_CHARACTER_PROPERTY_INDEX)
                {
                    errorStr += "Operands cannot be adjacent in an expression.\n";
                    success = false; goto error;
                }
                if (previousToken.m_type == Token::TOKEN_TYPE_OPERATOR)
                {
                    if (getFunctionArgumentCount(currentToken.m_operator) != 0)
                    {
                        decreaseExpressionOnClosingParentheses.pushBack(true);
                    }
                }
                else
                {
                    decreaseExpressionOnClosingParentheses.pushBack(false);
                }
                if (getFunctionArgumentCount(currentToken.m_operator) == 0 && numPendingOperands > 0 &&
                    previousToken.m_type == Token::TOKEN_TYPE_OPERATOR)
                {
                    numPendingOperands--;
                }
            }
            else
            {
                if (previousToken.m_type == Token::TOKEN_TYPE_CLOSING_PAREN)
                {
                    errorStr += "Unary operator should not have a left operand.\n";
                    success = false; goto error;
                }
                if (previousToken.m_type != Token::TOKEN_TYPE_OPERATOR || isTokenFunction(previousToken.m_operator))
                {
                    numPendingOperands++;
                }
            }

            for (;;)
            {
                if (tokenStack.getSize() == 0)
                {
                    tokenStack.pushBack(currentToken);
                    break;
                }
                Token token = tokenStack.back();
                const int stackPrecedence = getPrecedence(token.m_operator);
                const int precedence = getPrecedence(currentToken.m_operator);
                if (isOperatorLeftAssociative(currentToken.m_operator))
                {
                    if (stackPrecedence != -1 && precedence <= stackPrecedence)
                    {
                        tokenStack.popBack();
                    }
                    else
                    {
                        tokenStack.pushBack(currentToken);
                        break;
                    }
                }
                else
                {
                    if (stackPrecedence != -1 && precedence < stackPrecedence)
                    {
                        tokenStack.popBack();
                    }
                    else
                    {
                        tokenStack.pushBack(currentToken);
                        break;
                    }
                }
                m_rpn.pushBack(token);
            }
        }
        else if (currentToken.m_type == Token::TOKEN_TYPE_COMMA)
        {
            if (!isInsideFunctionExpression.back())
            {
                errorStr += "A comma cannot appear outside a function expression.\n";
                success = false; goto error;
            }
            if (previousToken.m_type == Token::TOKEN_TYPE_OPENING_PAREN ||
                (previousToken.m_type == Token::TOKEN_TYPE_OPERATOR && getFunctionArgumentCount(previousToken.m_operator) != 0) ||
                previousToken.m_type == Token::TOKEN_TYPE_COMMA)
            {
                errorStr += "Invalid function expression.\n";
                success = false; goto error;
            }
            while (tokenStack.getSize() > 0 && tokenStack.back().m_type == Token::TOKEN_TYPE_OPERATOR)
            {
                m_rpn.pushBack(tokenStack.back());
                tokenStack.popBack();
            }
            tokenStack.pushBack(currentToken);
        }
        else
        {
            if (previousToken.m_type == Token::TOKEN_TYPE_NUMBER || previousToken.m_type == Token::TOKEN_TYPE_VARIABLE_INDEX ||
                previousToken.m_type == Token::TOKEN_TYPE_CLOSING_PAREN || previousToken.m_type == Token::TOKEN_TYPE_CHARACTER_PROPERTY_INDEX ||
                (previousToken.m_type == Token::TOKEN_TYPE_OPERATOR && isTokenFunction(previousToken.m_operator)))
            {
                errorStr += "Operands cannot be adjacent in an expression.\n";
                success = false; goto error;
            }
            if (numPendingOperands > 0 && previousToken.m_type == Token::TOKEN_TYPE_OPERATOR)
            {
                numPendingOperands--;
            }
            m_rpn.pushBack(currentToken);
        }
        previousToken = currentToken;
        hkString::memSet(&currentToken, 0, sizeof(Token));
    }

    if (currIndex < hkString::strLen(expression))
    {
        errorStr += "Invalid token found.\n";
        m_rpn.setSize(rpnStartIndex);
        goto done;
    }
    while (tokenStack.getSize() > 0)
    {
        Token poppedToken = tokenStack.back();
        tokenStack.popBack();
        if (poppedToken.m_type == Token::TOKEN_TYPE_OPENING_PAREN)
        {
            Token token = tokenStack.back();
            if (token.m_type == Token::TOKEN_TYPE_OPERATOR && isTokenFunction(token.m_operator))
            {
                errorStr += "Missing closing parenthesis for a function.\n";
                m_rpn.setSize(rpnStartIndex);
                goto done;
            }
            else
            {
                errorStr += "Opening parentheses should have corresponding closing parentheses.\n";
                m_rpn.setSize(rpnStartIndex);
                goto done;
            }
        }
        if (poppedToken.m_type == Token::TOKEN_TYPE_OPERATOR && isTokenFunction(poppedToken.m_operator) &&
            getFunctionArgumentCount(poppedToken.m_operator) != 0)
        {
            errorStr += "Invalid function expression.\n";
            m_rpn.setSize(rpnStartIndex);
            goto done;
        }
        m_rpn.pushBack(poppedToken);
    }
    if (numPendingOperands > 0)
    {
        errorStr += "Invalid expression.\n";
        m_rpn.setSize(rpnStartIndex);
        goto done;
    }
    success = true;
    goto done;

error:
    m_rpn.setSize(rpnStartIndex);
done:
    m_expressionToRpnIndex.pushBack(rpnStartIndex);
    m_numExpressions++;
    return success;
}
