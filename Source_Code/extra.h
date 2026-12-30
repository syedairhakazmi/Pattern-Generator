#pragma once
#include "patterns.h"
namespace e0 {
int run() {
    int n; cin>>n; int s=1; while(n--) s*=3;
    for(int r=0;r<s;r++){
        for(int c=0;c<s;c++){
            bool hole=false;
            for(int a=r,b=c;a||b;a/=3,b/=3)
                if(a%3==1&&b%3==1) hole=true;
            cout<<(hole?"  ":"# ");
        }
        cout<<endl;
    }
    return 0;
}
}
namespace e1 {
int run() {
    int n; cin>>n;
    string row(2*n-1,' '); row[n-1]='#';
    for(int i=0;i<n;i++){
        cout<<row<<endl;
        string next=row;
        for(int j=0;j<(int)row.size();j++){
            bool l=j>0&&row[j-1]=='#', m=row[j]=='#';
            bool r=j+1<(int)row.size()&&row[j+1]=='#';
            next[j]=(l!=(m||r))?'#':' ';
        }
        row=next;
    }
    return 0;
}
}
namespace e2 {
int run() {
    int n; cin>>n;
    int h=n/2;
    for(int y=h;y>=-h;y--){
        for(int x=-h;x<=h;x++){
            int k=max(abs(x),abs(y)), m=(2*k+1)*(2*k+1), v;
            if(y==-k) v=m-(k-x);
            else if(x==-k) v=m-2*k-(y+k);
            else if(y==k) v=m-4*k-(x+k);
            else v=m-6*k-(k-y);
            bool prime=v>1;
            for(int d=2;d*d<=v;d++) if(v%d==0) prime=false;
            cout<<(prime?"* ":". ");
        }
        cout<<endl;
    }
    return 0;
}
}
namespace e3 {
int run() {
    int h; cin>>h; int w=h*3;
    for(int r=0;r<h;r++){
        for(int c=0;c<w;c++){
            double a=-2.0+2.6*c/w, b=-1.2+2.4*r/(h-1), x=0, y=0;
            int i=0;
            while(i<40&&x*x+y*y<4){
                double t=x*x-y*y+a; y=2*x*y+b; x=t; i++;
            }
            cout<<" .:-=+*%@#"[i*9/40];
        }
        cout<<endl;
    }
    return 0;
}
}
namespace e4 {
int run() {
    int n; cin>>n;
    for(int i=0;i<n;i++){
        int a=(int)lround(8+8*sin(i*0.5)), b=16-a;
        string s(17,' ');
        for(int j=min(a,b)+1;j<max(a,b);j++) if(i%2==0) s[j]='-';
        s[a]='O'; s[b]='O';
        cout<<s<<endl;
    }
    return 0;
}
}
namespace e5 {
int run() {
    int n, seed; cin>>n>>seed;
    unsigned s=seed;
    cout<<string(2*n,'_')<<endl;
    for(int r=0;r<n;r++){
        for(int c=0;c<n;c++){
            s=s*1103515245u+12345u;
            cout<<((s>>16)&1?"/":"\\")<<((s>>17)&1?"_":" ");
        }
        cout<<endl;
    }
    return 0;
}
}
namespace e6 {
int run() {
    int n; cin>>n;
    for(int y=-n;y<=n;y++){
        for(int x=-n;x<=n;x++){
            int d=(int)sqrt((double)(x*x+y*y));
            cout<<(d>n?"  ":d%2?". ":"@ ");
        }
        cout<<endl;
    }
    return 0;
}
}
namespace e7 {
int run() {
    int n; cin>>n;
    for(int y=-n;y<n;y++){
        for(int x=-n;x<n;x++){
            double u=x+0.5, v=y+0.5;
            bool on=u*v>0 ? fabs(u)<fabs(v) : fabs(u)>fabs(v);
            cout<<(on?"# ":"  ");
        }
        cout<<endl;
    }
    return 0;
}
}
namespace e8 {
int run() {
    int n; cin>>n;
    for(int y=-n;y<=n;y++){
        for(int c=0;c<=10*n;c++){
            double x=c/2.0, dx=x-3*n;
            char p=' ';
            if(dx*dx+4*y*y<=4*n*n+0.5) p=(c+y+2*n)%3==0?')':'*';
            else if(x<=n && abs(y)<=n-x+0.5) p='>';
            if(y==-(n/3) && c==8*n) p='O';
            if(y==n/3 && c>=9*n) p=' ';
            cout<<p;
        }
        cout<<endl;
    }
    return 0;
}
}
inline int (*const EXTRA[9])() = {e0::run,e1::run,e2::run,e3::run,e4::run,e5::run,e6::run,e7::run,e8::run};
inline const char* EXTRA_CPP[9] = {
R"~~(#include <iostream>
#include <cmath>
#include <algorithm>
using namespace std;

int main() {
    int n; cin>>n; int s=1; while(n--) s*=3;
    for(int r=0;r<s;r++){
        for(int c=0;c<s;c++){
            bool hole=false;
            for(int a=r,b=c;a||b;a/=3,b/=3)
                if(a%3==1&&b%3==1) hole=true;
            cout<<(hole?"  ":"# ");
        }
        cout<<endl;
    }
})~~",
R"~~(#include <iostream>
#include <cmath>
#include <algorithm>
using namespace std;

int main() {
    int n; cin>>n;
    string row(2*n-1,' '); row[n-1]='#';
    for(int i=0;i<n;i++){
        cout<<row<<endl;
        string next=row;
        for(int j=0;j<(int)row.size();j++){
            bool l=j>0&&row[j-1]=='#', m=row[j]=='#';
            bool r=j+1<(int)row.size()&&row[j+1]=='#';
            next[j]=(l!=(m||r))?'#':' ';
        }
        row=next;
    }
})~~",
R"~~(#include <iostream>
#include <cmath>
#include <algorithm>
using namespace std;

int main() {
    int n; cin>>n;
    int h=n/2;
    for(int y=h;y>=-h;y--){
        for(int x=-h;x<=h;x++){
            int k=max(abs(x),abs(y)), m=(2*k+1)*(2*k+1), v;
            if(y==-k) v=m-(k-x);
            else if(x==-k) v=m-2*k-(y+k);
            else if(y==k) v=m-4*k-(x+k);
            else v=m-6*k-(k-y);
            bool prime=v>1;
            for(int d=2;d*d<=v;d++) if(v%d==0) prime=false;
            cout<<(prime?"* ":". ");
        }
        cout<<endl;
    }
})~~",
R"~~(#include <iostream>
#include <cmath>
#include <algorithm>
using namespace std;

int main() {
    int h; cin>>h; int w=h*3;
    for(int r=0;r<h;r++){
        for(int c=0;c<w;c++){
            double a=-2.0+2.6*c/w, b=-1.2+2.4*r/(h-1), x=0, y=0;
            int i=0;
            while(i<40&&x*x+y*y<4){
                double t=x*x-y*y+a; y=2*x*y+b; x=t; i++;
            }
            cout<<" .:-=+*%@#"[i*9/40];
        }
        cout<<endl;
    }
})~~",
R"~~(#include <iostream>
#include <cmath>
#include <algorithm>
using namespace std;

int main() {
    int n; cin>>n;
    for(int i=0;i<n;i++){
        int a=(int)lround(8+8*sin(i*0.5)), b=16-a;
        string s(17,' ');
        for(int j=min(a,b)+1;j<max(a,b);j++) if(i%2==0) s[j]='-';
        s[a]='O'; s[b]='O';
        cout<<s<<endl;
    }
})~~",
R"~~(#include <iostream>
#include <cmath>
#include <algorithm>
using namespace std;

int main() {
    int n, seed; cin>>n>>seed;
    unsigned s=seed;
    cout<<string(2*n,'_')<<endl;
    for(int r=0;r<n;r++){
        for(int c=0;c<n;c++){
            s=s*1103515245u+12345u;
            cout<<((s>>16)&1?"/":"\\")<<((s>>17)&1?"_":" ");
        }
        cout<<endl;
    }
})~~",
R"~~(#include <iostream>
#include <cmath>
#include <algorithm>
using namespace std;

int main() {
    int n; cin>>n;
    for(int y=-n;y<=n;y++){
        for(int x=-n;x<=n;x++){
            int d=(int)sqrt((double)(x*x+y*y));
            cout<<(d>n?"  ":d%2?". ":"@ ");
        }
        cout<<endl;
    }
})~~",
R"~~(#include <iostream>
#include <cmath>
#include <algorithm>
using namespace std;

int main() {
    int n; cin>>n;
    for(int y=-n;y<n;y++){
        for(int x=-n;x<n;x++){
            double u=x+0.5, v=y+0.5;
            bool on=u*v>0 ? fabs(u)<fabs(v) : fabs(u)>fabs(v);
            cout<<(on?"# ":"  ");
        }
        cout<<endl;
    }
})~~",
R"~~(#include <iostream>
#include <cmath>
#include <algorithm>
using namespace std;

int main() {
    int n; cin>>n;
    for(int y=-n;y<=n;y++){
        for(int c=0;c<=10*n;c++){
            double x=c/2.0, dx=x-3*n;
            char p=' ';
            if(dx*dx+4*y*y<=4*n*n+0.5) p=(c+y+2*n)%3==0?')':'*';
            else if(x<=n && abs(y)<=n-x+0.5) p='>';
            if(y==-(n/3) && c==8*n) p='O';
            if(y==n/3 && c>=9*n) p=' ';
            cout<<p;
        }
        cout<<endl;
    }
})~~"};
inline const char* EXTRA_PY[9] = {
R"~~(n=int(input()); s=3**n
for r in range(s):
    line=''
    for c in range(s):
        a,b,hole=r,c,False
        while a or b:
            if a%3==1 and b%3==1: hole=True
            a//=3; b//=3
        line+='  ' if hole else '# '
    print(line))~~",
R"~~(n=int(input())
row=[' ']*(2*n-1); row[n-1]='#'
for i in range(n):
    print(''.join(row))
    nxt=row[:]
    for j in range(len(row)):
        l=j>0 and row[j-1]=='#'; m=row[j]=='#'
        r=j+1<len(row) and row[j+1]=='#'
        nxt[j]='#' if l!=(m or r) else ' '
    row=nxt)~~",
R"~~(n=int(input()); h=n//2
for y in range(h,-h-1,-1):
    line=''
    for x in range(-h,h+1):
        k=max(abs(x),abs(y)); m=(2*k+1)**2
        if y==-k: v=m-(k-x)
        elif x==-k: v=m-2*k-(y+k)
        elif y==k: v=m-4*k-(x+k)
        else: v=m-6*k-(k-y)
        prime=v>1 and all(v%d for d in range(2,int(v**0.5)+1))
        line+='* ' if prime else '. '
    print(line))~~",
R"~~(h=int(input()); w=h*3
for r in range(h):
    line=''
    for c in range(w):
        a=-2.0+2.6*c/w; b=-1.2+2.4*r/(h-1)
        x=y=0.0; i=0
        while i<40 and x*x+y*y<4:
            x,y=x*x-y*y+a, 2*x*y+b; i+=1
        line+=' .:-=+*%@#'[i*9//40]
    print(line))~~",
R"~~(import math
n=int(input())
for i in range(n):
    a=int(8+8*math.sin(i*0.5)+0.5); b=16-a
    s=[' ']*17
    for j in range(min(a,b)+1,max(a,b)):
        if i%2==0: s[j]='-'
    s[a]=s[b]='O'
    print(''.join(s)))~~",
R"~~(n=int(input()); s=int(input())
print('_'*(2*n))
for r in range(n):
    line=''
    for c in range(n):
        s=(s*1103515245+12345)%2**32
        line+='/' if (s>>16)&1 else '\\'
        line+='_' if (s>>17)&1 else ' '
    print(line))~~",
R"~~(n=int(input())
for y in range(-n,n+1):
    line=''
    for x in range(-n,n+1):
        d=int((x*x+y*y)**0.5)
        line+='  ' if d>n else '. ' if d%2 else '@ '
    print(line))~~",
R"~~(n=int(input())
for y in range(-n,n):
    line=''
    for x in range(-n,n):
        u,v=x+0.5,y+0.5
        on=abs(u)<abs(v) if u*v>0 else abs(u)>abs(v)
        line+='# ' if on else '  '
    print(line))~~",
R"~~(n=int(input())
for y in range(-n,n+1):
    line=''
    for c in range(10*n+1):
        x=c/2; dx=x-3*n
        p=' '
        if dx*dx+4*y*y<=4*n*n+0.5: p=')' if (c+y+2*n)%3==0 else '*'
        elif x<=n and abs(y)<=n-x+0.5: p='>'
        if y==-(n//3) and c==8*n: p='O'
        if y==n//3 and c>=9*n: p=' '
        line+=p
    print(line))~~"};
