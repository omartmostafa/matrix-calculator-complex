#include <bits/stdc++.h>
using namespace std;
using C = complex<double>;
using M = vector<vector<C>>;

// ==================== omar mohamed mostafa 2500469: INPUT ====================
// Reads numbers (real or complex) and validates the matrix string.
C number(string s) { 
    if (s.empty()) throw 1; //12a
    if (s.back() != 'i' && s.back() != 'I') {
        size_t p;
        double x = stod(s, &p);
        if (p != s.size() || !isfinite(x)) throw 1;
        return x;
    }
    s.pop_back(); //+i
    if (s.empty() || s == "+") return C(0, 1); 
    if (s == "-") return C(0, -1);

    int k = -1; //1+i
    for (int i = 1; i < (int)s.size(); i++)
        if ((s[i] == '+' || s[i] == '-')) k = i;

    if (k == -1) return C(0, stod(s));
    string im = s.substr(k);
    if (im == "+") im = "1"; 
    if (im == "-") im = "-1";
    return C(stod(s.substr(0, k)), stod(im));
}

M readMatrix(string s) { //[1 2;3 4]
    if (s.size() < 3 || s[0] != '[' || s.back() != ']') throw 1;
    s = s.substr(1, s.size()-2);
    M a;
    string row;
    stringstream ss(s);
    int cols = -1;

    while (getline(ss, row, ';')) {
        stringstream rs(row);
        string x;//1 2 3 
        vector<C> r;
        while (rs >> x) r.push_back(number(x));
        if (r.empty()) throw 1;
        if (cols == -1) cols = r.size();
        if ((int)r.size() != cols) throw 1;
        a.push_back(r);
    }
    if (a.empty() || a.size() > 100 || cols > 100) throw 1;
    return a;
}

// ==================== PERSON 2: BASIC OPERATIONS ====================
void square(const M& a) {
    if (a.size() != a[0].size()) throw 1;
}
void same(const M& a, const M& b) {
    if (a.size()!=b.size() || a[0].size()!=b[0].size()) throw 1;
}
M add(M a, M b, int sign=1) {
    same(a,b);
    for (int i=0;i<(int)a.size();i++)
        for (int j=0;j<(int)a[0].size();j++) a[i][j] += (double)sign*b[i][j];
    return a;
}
M mul(const M& a, const M& b) {
    if (a[0].size()!=b.size()) throw 1;
    M c(a.size(), vector<C>(b[0].size()));
    for (int i=0;i<(int)a.size();i++)
        for (int k=0;k<(int)b.size();k++)
            for (int j=0;j<(int)b[0].size();j++) c[i][j] += a[i][k]*b[k][j];
    return c;
}
M trans(M a) {
    M t(a[0].size(), vector<C>(a.size()));
    for(int i=0;i<(int)a.size();i++)
        for(int j=0;j<(int)a[0].size();j++) t[j][i]=a[i][j];
    return t;
}

// ==================== PERSON 3: DETERMINANT & INVERSE ====================
C det(M a) {
    square(a);
    C d=1;
    int n=a.size();
    for(int i=0;i<n;i++) {
        int p=i;
        for(int r=i+1;r<n;r++) if(abs(a[r][i])>abs(a[p][i])) p=r;
        if(abs(a[p][i])<1e-12) return 0;
        if(p!=i) swap(a[p],a[i]), d=-d;
        C v=a[i][i]; d*=v;
        for(int r=i+1;r<n;r++) {
            C f=a[r][i]/v;
            for(int j=i+1;j<n;j++) a[r][j]-=f*a[i][j];
        }
    }
    return d;
}
M inverse(M a) {
    square(a);
    int n=a.size();
    M b(n,vector<C>(n));
    for(int i=0;i<n;i++) b[i][i]=1;
    for(int i=0;i<n;i++) {
        int p=i;
        for(int r=i+1;r<n;r++) if(abs(a[r][i])>abs(a[p][i])) p=r;
        if(abs(a[p][i])<1e-12) throw 1;
        swap(a[p],a[i]); swap(b[p],b[i]);
        C v=a[i][i];
        for(int j=0;j<n;j++) a[i][j]/=v, b[i][j]/=v;
        for(int r=0;r<n;r++) if(r!=i) {
            C f=a[r][i];
            for(int j=0;j<n;j++) a[r][j]-=f*a[i][j], b[r][j]-=f*b[i][j];
        }
    }
    return b;
}

// ==================== PERSON 4: POWER & OUTPUT ====================
M power(M a, unsigned int n) {
    square(a);
    int sz=a.size();
    M b(sz,vector<C>(sz));
    for(int i=0;i<sz;i++) b[i][i]=1;
    while(n) {
        if(n&1) b=mul(b,a);
        n>>=1;
        if(n) a=mul(a,a);
    }
    return b;
}
string clean(double x) {
    if(abs(x)<1e-9) x=0;
    ostringstream s;
    s<<fixed<<setprecision(6)<<x;
    string t=s.str();
    while(t.size()>1 && t.back()=='0') t.pop_back();
    if(t.back()=='.') t.pop_back();
    return t;
}
string show(C z) {
    double a=abs(z.real())<1e-9?0:z.real(), b=abs(z.imag())<1e-9?0:z.imag();
    if(b==0) return clean(a);
    if(a==0) return (b==1?"":b==-1?"-":clean(b))+"i";
    return clean(a)+(b>0?"+":"")+clean(b)+"i";
}
void print(M a) {
    cout<<"[";
    for(int i=0;i<(int)a.size();i++) {
        if(i) cout<<";";
        for(int j=0;j<(int)a[i].size();j++) {
            if(j) cout<<" ";
            cout<<show(a[i][j]);
        }
    }
    cout<<"]\n";
}

// ==================== PERSON 5: MAIN PROGRAM ====================
int main() {
    try {
        string s, op;
        if(!getline(cin >> ws, s) || !getline(cin, op)) throw 1;
        M a=readMatrix(s), ans;

        if(op=="T") ans=trans(a);
        else if(op=="I") ans=inverse(a);
        else if(op=="D") ans={{det(a)}};
        else if(op=="^") {
            string p;
            if(!getline(cin >> ws, p) || p.empty()) throw 1;
            for(char c:p) if(!isdigit((unsigned char)c)) throw 1;
            unsigned long long n=stoull(p);
            if(n==0 || n>4294967295ULL) throw 1;
            ans=power(a,(unsigned int)n);
        } else if(op=="+" || op=="-" || op=="*" || op=="/") {
            string t;
            if(!getline(cin >> ws, t)) throw 1;
            M b=readMatrix(t);
            if(op=="+") ans=add(a,b);
            if(op=="-") ans=add(a,b,-1);
            if(op=="*") ans=mul(a,b);
            if(op=="/") ans=mul(a,inverse(b));
        } else throw 1;

        print(ans);
    } catch(...) {
        cout<<"ERROR\n";
    }
}
