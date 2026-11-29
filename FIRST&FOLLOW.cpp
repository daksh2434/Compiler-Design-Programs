#include<iostream>
#include<vector>
#include<set>
using namespace std;
vector<set<char>> fi(26), fo(26);

void first(vector<string> prod, char ch)
{
    for(auto p : prod)
    {
        if(p[0] != ch) continue;
        for(int j=3; j<p.size();)
        {
            char c = p[j];
            if(c == '/' || c == '#')
            {
                if(c == '#') fi[ch-'A'].insert('#');
                j++;
                continue;
            }
            if(c >= 'a' && c <= 'z')
            {
                fi[ch-'A'].insert(c);
                while(j<p.size() && p[j]!='/') j++;
                j++;
                continue;
            }
            if(c >= 'A' && c <= 'Z')
            {
                fi[ch-'A'].insert(fi[c-'A'].begin(), fi[c-'A'].end());
                fi[ch-'A'].erase('#');
                if(fi[c-'A'].count('#')) j++;
                else
                {
                    while(j<p.size() && p[j]!='/') j++;
                    j++;
                }
            }
        }
    }
}
void follow(vector<string> prod, char start)
{
    fo[start-'A'].insert('$');
    while(true)
    {
        auto old = fo;
        for(auto p : prod)
        {
            char lhs = p[0];
            for(int j=3; j<p.size(); j++)
            {
                char ch = p[j];
                if(ch<'A' || ch>'Z') continue;
                int k=j+1;
                bool nullable=true;
                while(k<p.size() && p[k]!='/')
                {
                    char c=p[k];
                    if(c>='a' && c<='z')
                    {
                        fo[ch-'A'].insert(c);
                        nullable=false;
                        break;
                    }
                    if(c>='A' && c<='Z')
                    {
                        for(char x:fi[c-'A'])
                            if(x!='#') fo[ch-'A'].insert(x);
                        if(!fi[c-'A'].count('#'))
                        {
                            nullable=false;
                            break;
                        }
                    }
                    k++;
                }
                if(nullable)
                    fo[ch-'A'].insert(fo[lhs-'A'].begin(),fo[lhs-'A'].end());
            }
        }
        if(old==fo) break;
    }
}
int main(){
    vector<string> prod={"S->Aa/a/#","A->Aa/b/#"};
    set<char> nt;
    for(auto p:prod) nt.insert(p[0]);
    while(true)
    {
        auto old=fi;
        for(char ch:nt) first(prod,ch);
        if(old==fi) break;
    }
    follow(prod,prod[0][0]);
    cout<<"FIRST:\n";
    for(char ch:nt)
    {
        cout<<ch<<" = {";
        for(char c:fi[ch-'A']) cout<<c<<",";
        cout<<"}\n";
    }
    cout<<"\nFOLLOW:\n";
    for(char ch:nt)
    {
        cout<<ch<<" = {";
        for(char c:fo[ch-'A']) cout<<c<<",";
        cout<<"}\n";
    }
}
