#include<iostream>
#include<string>
using namespace std;

class Node
{
    public:
    int PRN;
    string name;
    string designation;
    string year;
    Node* next;

    Node(int prn, string n, string d, string y)
    {
        PRN=prn;
        name=n;
        designation=d;
        year=y;
        next=NULL;
    }
};

class VertexClub
{
    Node* head;

    public:
    VertexClub()
    {
        head=NULL;
    }

    void addPresident(int prn, string n,string y)
    {
        Node* newNode= new Node(prn,n,"President",y);
        if (head==NULL)
        {
            head=newNode;
            return;
        }

        newNode->next=head;
        head=newNode;

        cout<<"President Added!!"<<endl;
    }

    void addSecretary(int prn, string n, string y)
    {
        Node* newNode= new Node(prn,n,"Secretary",y);
        if(head==NULL)
        {
            head=newNode;
            return;
        }
        
        Node* temp=head;
        while(temp->next!=NULL)
        {
            temp=temp->next;
        }
        temp->next=newNode;
        cout<<"Secretary Added!!"<<endl;
    }

    void addMember(int prn, string n, string y)
    {
        Node* newNode= new Node(prn,n,"Member",y);
        if(head==NULL)
        {
            cout<<"Add President and Secretary First!!"<<endl;
        }

        Node* temp=head;
        while(temp->next!=NULL && temp->next->designation!="Secretary")
        {
            temp=temp->next;
        }

        newNode->next=temp->next;
        temp->next=newNode;
    }

    void display()
    {
        if(head==NULL)
        {
            cout<<"No members found!!";
            return;
        }

        Node* temp=head;
        while(temp!=NULL)
        {
            cout<<temp->PRN<<" "<<temp->name<<" "<<temp->year<<" "<<temp->designation<<endl;
            temp=temp->next;
        }
    }
};

int main()
{
    VertexClub vc;
    int c,prn;
    string yr, name;

    do
    {
        cout<<"__________________________________"<<endl;
        cout<<"1. Add President"<<endl;
        cout<<"2. Add Secretary"<<endl;
        cout<<"3. Add Member"<<endl;
        cout<<"4. Display Members"<<endl;
        cout<<"5. Exit"<<endl;
        cout<<"Enter your choice:";
        cin>>c;

        switch (c)
        {
            case 1:
            cout<<"Enter PRN no.:";
            cin>>prn;
            cout<<"Enter name:";
            cin>>name;
            cout<<"Enter year:";
            cin>>yr;
            vc.addPresident(prn,name,yr);
            break;

            case 2:
            cout<<"Enter PRN no.:";
            cin>>prn;
            cout<<"Enter name:";
            cin>>name;
            cout<<"Enter year:";
            cin>>yr;
            vc.addSecretary(prn,name,yr);
            break;

            case 3:
            cout<<"Enter PRN no.:";
            cin>>prn;
            cout<<"Enter name:";
            cin>>name;
            cout<<"Enter year:";
            cin>>yr;
            vc.addMember(prn,name,yr);
            break;

            case 4:
            cout<<"The members are:"<<endl;
            vc.display();

            case 5:
            cout<<"Exiting..."<<endl;
            break;
        
            default:
            cout<<"Invalid Choice!!";
            break;
        }
    } while (c!=5);

    return 0;
    
}