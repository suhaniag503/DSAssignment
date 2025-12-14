#include <iostream>
using namespace std;

class Stroperations
{
    public:
char str1[20],str2[20];
int c;
void accept()
{
    cout<<"Enter the String: ";
    cin>>str1;
    cout<<"\n-------------------";
    cout<<"\n1. Copy String";
    cout<<"\n2. Length of String";
    cout<<"\n3. Concat String";
    cout<<"\n4. Reverse String";
    cout<<"\n5. Exit";
    do{
    cout<<"\nEnter your Choice: ";
    cin>>c;
    switch(c)
    {
        case 1:
        strcopy();
        break;
        case 2:
        strlength();
        break;
        case 3:
        strconcat();
        break;
        case 4:
        strreverse();
        break;
        case 5:
        cout<<"\nExiting...";
        break;
        default:
        cout<<"\n Invalid Choice!!";
        break;
    }
    }while(c!=5);

}
void strcopy()
{
    int i=0;
    for (i=0; str1[i]!='\0'; i++)
    {
        str2[i]=str1[i];
    }
    str2[i]='\0';
    cout<<"\nOriginal String:"<<str1;
    cout<<"\nCopied String:"<<str2;
}

void strlength()
{
    int len=0;
    while(str1[len]!='\0')
    {
        len++;
    }
    cout<<"\nLength of String:"<<len;
}

void strconcat()
{
    cout<<"\nEnter String 2: ";
    cin>>str2;
    int i,j;
    for(i=0; str1[i]!='\0';i++);
    for(j=0; str2[j]!='\0';j++,i++)
    {
        str1[i]=str2[j];
    }
    str1[i]='\0';
    cout<<"\n Concated String is: "<<str1;
}

void strreverse()
{
    int l=0;
    while(str1[l]!='\0')
    {
        l++;
    }
    char temp;
    int start=0;
    int end= l-1;
    while(start<end)
    {
        temp=str1[start];
        str1[start]=str1[end];
        str1[end]=temp;

        start++;
        end--;
    }
    cout<<"\nReversed String:"<<str1;
}

};

int main()
{
    Stroperations s;
    system("cls");
    s.accept();
    return 0;
}