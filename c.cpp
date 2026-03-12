#include<iostream>
#include<vector>//数组
#include<set>//集合，数据大小自动排序
#include<map>//键值对
#include<stack>//栈
#include<queue>//队列序集合
#include<unordered_map>//无序键值对
#include<unordered_set>//无
using namespace std;
struct sud{
    string s;
    int name;
};

void cs(int &b)
{
    b=b+1;
}


int main()
{
    /*
    int n;
    cin>>n;
    cout<<"hello world"<<n<<endl;
    return 0;
    */
   sud a[10];
   a[2].name=3;
   a[2].s="lihua";
//string
   /*
   string s1="hello";
   string s2=" world";
   string s=s1+s2;
   getline(cin,s);
   string s_sub=s.substr(0);
   cs(a[2].name);
   cout<<s_sub<<endl;
   cout<<a[2].name<<endl<<a[2].s<<endl;
   */
//vector的使用
   vector <int> v;
   cout<<v.size()<<endl;
   v.resize(10);
   cout<<v.size()<<endl;
   for(int i=0;i<10;i++)
   {
        v[i]=i;
   }
   for(int i=0;i<10;i++)
   {
        cout<<v[i]<<" ";
   }
   cout<<endl;
   v.push_back(15);
   for(int i=0;i<11;i++)
   {
        cout<<v[i]<<" ";s
   }
   cout<<endl;
   vector <int> d(10,2);
   for(auto h=d.begin();h!=d.end();h++)//迭代器
     cout<<*h<<" ";
//set数组
   set <int> set1;
   set1.insert(1);
   set1.insert(3);
   set1.insert(2);
   for(auto h=set1.begin();h!=set1.end();h++)
     cout<<*h<<" ";
   set1.erase(1);
   cout<<endl;
   for(auto h=set1.begin();h!=set1.end();h++)
     cout<<*h<<" ";
   cout<<endl;
   cout<<(set1.find(2)!=set1.end())<<endl;
   cout<<(set1.find(1)!=set1.end())<<endl;
//键值对
   map <string,int> m;
   m["hello"]=1;
   m["nihao"]=2;
   m["love"]=3;
   cout<<"hello : "<<m["hello"]<<endl;
   for(auto p=m.begin();p!=m.end();p++)
     cout<<p->first<<" "<<p->second<<endl;
   cout<<m.size()<<endl;
//栈
   stack <int> stack1;
   stack1.push(1);
   stack1.push(2);
   stack1.push(3);
   cout<<stack1.top()<<endl;
   stack1.pop();
   stack1.empty();
   cout<<stack1.top()<<endl;
   cout<<stack1.size()<<endl;
//队列
   queue <int> q;
   q.push(1);
   q.push(2);
   q.push(3);
   cout<<q.front()<<" "<<q.back()<<endl;
   q.pop();
   cout<<q.front()<<" "<<q.back()<<endl;
   return 0;
}