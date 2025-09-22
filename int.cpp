#include<iostream>
#include<string>
#include<stdexcept>

using namespace std;

class myint
{
    friend ostream& operator<<(ostream& cout,const myint& p);
    friend istream& operator>>(istream& cin,myint& p);

    private:
    int m_num;
    int *m_p;

    public:
    myint()
    {
        m_num = 0;
        m_p = new int(m_num);
    }

    ~myint()
    {
        if(m_p)
        {
            delete m_p;
            m_p = NULL;
        }
    }

    myint(const myint& p)
    {
        m_num = p.m_num;
        m_p = new int(*p.m_p);
    }

    myint& operator=(const myint& p)
    {
        if(this != &p)
        {
            m_num = p.m_num;
            delete m_p;
            m_p = new int(*p.m_p);
        }

        return *this;
    }

    myint operator+(const myint& b)
    {
        myint temp;
        temp.m_num = this->m_num + b.m_num;
        delete temp.m_p;
        temp.m_p = new int(temp.m_num);
        return temp;
    }

    myint operator-(const myint& b)
    {
        myint temp;
        temp.m_num = this->m_num - b.m_num;
        delete temp.m_p;
        temp.m_p = new int(temp.m_num);
        return temp;
    }

    myint operator*(const myint& b)
    {
        myint temp;
        temp.m_num = this->m_num * b.m_num;
        delete temp.m_p;
        temp.m_p = new int(temp.m_num);
        return temp;
    }

    myint operator/(const myint& b)
    {
        if(b.m_num == 0)
        {
            throw runtime_error("除数为零，错误");
        }
        myint temp;
        temp.m_num = this->m_num / b.m_num;
        delete temp.m_p;
        temp.m_p = new int(temp.m_num);
        return temp;
    }

    myint& operator++()
    {
        m_num++;
        return *this;
    }

    myint operator++(int)
    {
        myint temp = *this;
        m_num++;
        return temp;
    }

    myint& operator--()
    {
        m_num--;
        return *this;
    }

    myint operator--(int)
    {
        myint temp = *this;
        m_num--;
        return temp;
    }
    
    bool operator==(const myint& p)
    {
        return this->m_num == p.m_num;
    }

    bool operator!=(const myint& p)
    {
        return this->m_num != p.m_num;
    }

    bool operator>(const myint& p)
    {
        return this->m_num > p.m_num;
    }

    bool operator<(const myint& p)
    {
        return this->m_num < p.m_num;
    }

    bool operator<=(const myint& p)
    {
        return this->m_num <= p.m_num;
    }

    bool operator>=(const myint& p)
    {
        return this->m_num >= p.m_num;
    }
    
};
ostream& operator<<(ostream& cout,const myint& p)
    {
        cout << p.m_num;
        return cout;
    }

istream& operator>>(istream& cin,myint& p)
    {
        cin >> p.m_num;
        return cin;
    }

int main()
{
    myint a, b;
    cout << "请输入两个整数 a 和 b：";
    if (!(cin >> a >> b)) {
        cerr << "输入失败，请检查输入格式。" << endl;
        return 1;
    }

    cout << "\n-- 基本输出 --" << endl;
    cout << "a = " << a << endl;
    cout << "b = " << b << endl;

    cout << "\n-- 算术运算 --" << endl;
    cout << "a + b = " << (a + b) << endl;
    cout << "a - b = " << (a - b) << endl;
    cout << "a * b = " << (a * b) << endl;
    try {
        cout << "a / b = " << (a / b) << endl;
    }
    catch (const runtime_error& e) {
        cout << "捕获异常： " << e.what() << endl;
    }

    cout << "\n-- 自增/自减 测试 --" << endl;
    cout << "++a  = " << (++a) << endl;
    cout << "a++  = " << (a++) << "  （运算后 a = " << a << "）" << endl;
    cout << "--b  = " << (--b) << endl;
    cout << "b--  = " << (b--) << "  （运算后 b = " << b << "）" << endl;

    cout << "\n-- 比较运算 --" << endl;
    cout << boolalpha;
    cout << "a == b : " << (a == b) << endl;
    cout << "a != b : " << (a != b) << endl;
    cout << "a >  b : " << (a > b)  << endl;
    cout << "a <  b : " << (a < b)  << endl;
    cout << "a >= b : " << (a >= b) << endl;
    cout << "a <= b : " << (a <= b) << endl;
    cout << noboolalpha;

    cout << "\n-- 拷贝构造 & 赋值测试 --" << endl;
    myint c = a;    // 拷贝构造
    myint d;
    d = b;          // 赋值运算
    cout << "c (拷贝自 a) = " << c << endl;
    cout << "d (赋值自 b) = " << d << endl;

    cout << "\n-- 链式运算示例 --" << endl;
    myint e = a + b * c - d;
    cout << "e = a + b * c - d = " << e << endl;

    return 0;
}