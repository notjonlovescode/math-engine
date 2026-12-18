#include <iostream>
#include <vector>
#include <string>
#include <stdexcept>
#include <stack>
#include <cmath>

using namespace std;

// token for num, operator, (, )
struct token{
    enum class Type{Number, Operator, Open_bracket, Close_bracket, Variable};
    Type type;
    double value = 0;
    char op = '\0';

};

// creates tokens from string
vector<token> tokenize(string &expr)
{
    vector<token> tokenized;
    size_t i = 0;
    while(i < expr.size())
    {
        if(isspace(expr[i]))
        {
            i++;
            continue;
        }
        // change here to add multi-variable
        else if(expr[i] == 'x')
        {
            tokenized.push_back({token::Type::Variable, 0, '\0'});
            i++;
        }
        else if(expr[i] == '+' || expr[i] == '-' || expr[i] == '*' || expr[i] == '/' || expr[i] == '^')
        {
            tokenized.push_back({token::Type::Operator, 0, expr[i]});
            i++;
        }
        else if(expr[i] == '(')
        {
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
            tokenized.push_back({token::Type::Number, stod(numstr), '\0'});
        }
        else
            throw runtime_error(string("Unexpected character: ") + expr[i]);
    }

    return tokenized;
}
// precedence
int precedence(char &ops)
{
    switch(ops)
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

// right associative
bool right_associative(char &ch)
{
    if(ch == '^')
        return true;
    return false;
}

// shunting yard algorithm
vector<token> topostfix(vector<token> &infix)
{
    vector<token> output;
    stack<token> ops;
    for(token tok : infix)
    {

        // num -> output
        if(tok.type == token::Type::Number || tok.type == token::Type::Variable)
            output.push_back(tok);
        // higher or equal precedence ops -> output, lower precedenc ops -> ops
        else if(tok.type == token::Type::Operator)
        {
            while(!ops.empty() &&
                tok.type == token::Type::Operator)
            {
                if(ops.top().type == token::Type::Operator && right_associative(tok.op) && precedence(ops.top().op) > precedence(tok.op))
                {
                    output.push_back(ops.top());
                    ops.pop(); 
                }
                else if(ops.top().type == token::Type::Operator &&  precedence(ops.top().op) >= precedence(tok.op) && !right_associative(tok.op))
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

double evalpostfix(vector<token> &postfix, double x = 0)
{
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

int main()
{
    try{
        string s;
        cout << "Enter arthimetic: ";
        getline(cin, s);
        cout << s << endl;
        vector<token> tk = tokenize(s);
        cout << "Tokenize:" << endl;
        for(token t : tk)
        {
            if(t.type == token::Type::Number)
                cout << t.value << " ";
            else if(t.type == token::Type::Variable)
                cout << "x ";
            else
                cout << t.op << " ";
        }

        vector<token> postfix = topostfix(tk);
        cout << "PostFix: " << endl;
        for(token t : postfix)
        {
            if(t.type == token::Type::Number)
                cout << t.value << " ";
            else if(t.type == token::Type::Variable)
                cout << "x ";
            else
                cout << t.op << " ";
        }
        cout << "Eval code: " << evalpostfix(postfix, 2) << endl;
    }
    catch(runtime_error &e){

        cout << e.what() << endl;
    }

    return 0;
}