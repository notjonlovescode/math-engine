#include <iostream>
#include <vector>
#include <string>
#include <stdexcept>
#include <stack>
#include <cmath>
#include <cctype>

using namespace std;

// token for num, operator, (, )
struct token{
    enum class Type{Number, Operator, Open_bracket, Close_bracket, Variable, Unary_operator};
    Type type;
    double value = 0;
    char op = '\0';

};

void print_token_type(token &t)
{
    
    if(t.type == token::Type::Number)
        cout << "number" << endl;
    else if(t.type == token::Type::Operator)
        cout << "operator" << endl;
    else if(t.type == token::Type::Open_bracket)
        cout << "Open bracket" << endl;
    else if(t.type == token::Type::Close_bracket)
        cout << "Close bracket" << endl;
    else if(t.type == token::Type::Variable)
        cout << "Variable" << endl;
    else
        cout << "404" << endl;
}
// creates tokens from string 
vector<token> tokenize(const string &expr)
{
    vector<token> tokenized;
    size_t i = 0;
    while(i < expr.size()) // don't forgot to manually do i++
    {
        if(isspace(expr[i]))
        {
            i++;
            continue;
        }
        // change here to add multi-variable
        else if(expr[i] == 'x')
        {
            // coeff and vari multiplication implicit
            if(!tokenized.empty() && (tokenized[tokenized.size() - 1].type == token::Type::Number ||  tokenized[tokenized.size() - 1].type == token::Type::Close_bracket))
                tokenized.push_back({token::Type::Operator, 0, '*'});
            tokenized.push_back({token::Type::Variable, 0, '\0'});
            i++;
        } 
        else if(expr[i] == '+' || expr[i] == '-')
        {
            if(tokenized.empty() || tokenized[tokenized.size() - 1].type == token::Type::Operator ||
                tokenized[tokenized.size() - 1].type == token::Type::Unary_operator ||
                tokenized[tokenized.size() - 1].type == token::Type::Open_bracket)
                tokenized.push_back({token::Type::Unary_operator, 0, expr[i]});
            else
                tokenized.push_back({token::Type::Operator, 0, expr[i]});
            
            i++;
        }
        else if(expr[i] == '*' || expr[i] == '/' || expr[i] == '^')
        {
            tokenized.push_back({token::Type::Operator, 0, expr[i]});
            i++;
        }
        else if(expr[i] == '(')
        {
            
            // bracket multiplication
            if(!tokenized.empty() && 
            ((tokenized[tokenized.size() - 1].type != token::Type::Operator) && 
                (tokenized[tokenized.size() - 1].type != token::Type::Unary_operator) && 
            (tokenized[tokenized.size() - 1].type != token::Type::Open_bracket)))
            {
                tokenized.push_back({token::Type::Operator, 0, '*'});
            }
            
            tokenized.push_back({token::Type::Open_bracket, 0, '('});
            i++;
        }
        else if(expr[i] == ')')
        {
            tokenized.push_back({token::Type::Close_bracket, 0, ')'});
            i++;
        }
        else if(isdigit(expr[i])){
            string numstr;
            int point_counter = 0;
            while(i < expr.size() && (isdigit(expr[i]) || expr[i] == '.') && point_counter < 2)
            {
                if(expr[i] == '.')
                {
                    point_counter++;
                    if(point_counter > 1)
                        throw runtime_error(string("Invalid characters multiple dot"));
                }
                numstr += expr[i++];
            }
            if(!tokenized.empty() && tokenized[tokenized.size() - 1].type == token::Type::Close_bracket)
                tokenized.push_back({token::Type::Operator, 0, '*'});
            tokenized.push_back({token::Type::Number, stod(numstr), '\0'});
        }
        else
            throw runtime_error(string("Unexpected character: ") + expr[i]);
    }

    return tokenized;
}
// precedence
int precedence(token &ops)
{
    if(ops.type == token::Type::Operator)
    {
        switch(ops.op)
        {
            case '+': case '-':
                return 1;
                break;
            case '*': case '/':
                return 2;
                break;
            case '^':
                return 3;
                break;
            default:
                return -1;
                break;
        }
    }
    else if(ops.type == token::Type::Unary_operator)
        return 4;
    else
        return -1;
}

// right associative
bool right_associative(token &ch)
{
    if(ch.op == '^')
        return true;
    else if(ch.type == token::Type::Unary_operator)
        return true;
    return false;
}

// shunting yard algorithm
vector<token> topostfix(const vector<token> &infix)
{
    vector<token> output;
    stack<token> ops;
    for(token tok : infix)
    {

        // num -> output
        if(tok.type == token::Type::Number || tok.type == token::Type::Variable)
            output.push_back(tok);
        // higher or equal precedence ops -> output, lower precedenc ops -> ops
        else if(tok.type == token::Type::Operator || tok.type == token::Type::Unary_operator)
        {
            while(!ops.empty() &&
                (tok.type == token::Type::Operator || tok.type == token::Type::Unary_operator))
            {
                // for right associative
                if((ops.top().type == token::Type::Operator  || ops.top().type ==token::Type::Unary_operator) && 
                    right_associative(tok) && precedence(ops.top()) > precedence(tok))
                {
                    output.push_back(ops.top());
                    ops.pop(); 
                }
                else if((ops.top().type == token::Type::Operator || ops.top().type ==token::Type::Unary_operator )&&  
                    precedence(ops.top()) >= precedence(tok) && !right_associative(tok))
                {
                    output.push_back(ops.top());
                    ops.pop();
                }
                else
                    break;
            }
            ops.push(tok);
        }

        // bracket complete -> output
        else if(tok.type == token::Type::Close_bracket)
        {
            while(!ops.empty() && ops.top().type != token::Type::Open_bracket)
            {
                output.push_back(ops.top());
                ops.pop();
            }
            if(ops.empty())
                    throw runtime_error(string("Mismatched bracket"));
            if(ops.top().type == token::Type::Open_bracket)
                ops.pop();
        }
        else if(tok.type == token::Type::Open_bracket)
            ops.push(tok);

    }

    // remaining ops -> output
    while(!ops.empty())
    {
        if(ops.top().type == token::Type::Open_bracket)
            throw runtime_error(string("Mismatched bracket"));

        output.push_back(ops.top());
        ops.pop();
    }

    return output;
}

double evaluate(const string &s, double x = 0.0)
{

    vector<token> postfix = topostfix(tokenize(s));
    stack<token> st;
    for(token po : postfix)
    {
        if(po.type == token::Type::Number)
        {
            st.push(po);
        }
        else if(po.type == token::Type::Variable)
        {
            st.push({token::Type::Number, x, '\0'});
        }
        else if(po.type == token::Type::Operator)
        {
            if(st.size() < 2)
                throw runtime_error(string("Wrong input"));
            double b = st.top().value;
            st.pop();
            double a = st.top().value;
            st.pop();

            double tmp = 0;
            if (po.type == token::Type::Operator)
            {    
                switch(po.op)
                {
                    case '+':
                        tmp = a + b;
                        break;
                    case '-':
                        tmp = a - b;
                        break;
                    case '*':
                        tmp = a * b;
                        break;
                    case '/':
                        if(b == 0)
                            throw runtime_error(string("Division by 0"));
                        tmp = a / b;
                        break;
                    case '^':
                        tmp = pow(a, b);
                        break;
                    default:
                        throw runtime_error(string("something is wrong"));
                        break;
                }
            }
            st.push({token::Type::Number, tmp, '\0'});
        }
        else if(po.type == token::Type::Unary_operator)
        {
            if(st.empty())
                throw runtime_error(string("error"));

            double tmp = 0;
            double a = st.top().value;
            st.pop();
            
            if(po.op == '+')
                tmp = a;
            else if(po.op == '-')
                tmp = -a;
            else
                throw runtime_error(string("unknow unaray operator\n"));

            st.push({token::Type::Number, tmp, '\0'});
        }
    }

    if(st.size() == 1)
        return st.top().value;
    else
    {
        throw runtime_error(string("Somethig wrongs"));
    }
        
}


