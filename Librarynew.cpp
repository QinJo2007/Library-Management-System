#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

struct booknode{
    int bookID;
    string title;
    string author;
    string genre;
    int isavailable;
    booknode *next;
};
struct membernode{
    int memberID;
    int contact;
    string name;
    membernode *next;
};
struct borrownode{
    int borrowID;
    int bookID;
    int memberID;
    string borrowdate;
    string expected_returndate;
    string actual_returndate;
    int isreturned;
    borrownode *next;
};
struct waitnode{
    int bookID;
    int memberID;
    waitnode *next;
};

class library
{
    private:
        booknode *btop;
        booknode *btemp;
        membernode *mtop;
        membernode *mtemp;
        borrownode *brtop;
        borrownode *brtemp;
        waitnode *wtop;
        waitnode *wrear;
        int bookcount;
        int membercount;
        int borrowcount;

    public:
        library()
        {
            btop = NULL;
            btemp = NULL;
            mtop = NULL;
            brtop = NULL;
            wtop = NULL;
            wrear = NULL;
            bookcount = 0;
            membercount = 0;
            borrowcount = 0;
        }
        void addbook()
        {

            if (btop==NULL)
            {
                btop = new booknode;
                btop->bookID = ++bookcount;
                btop->isavailable = 1;
                btop->next = NULL;
                btemp = btop;
            }
            else
            {
                btemp = btop;
                while (btemp->next != NULL)
                {
                    btemp = btemp->next;
                }
                btemp->next = new booknode; 
                btemp = btemp->next;
                btemp->bookID = ++bookcount;
                btemp->isavailable = 1;//book default available when added
                btemp->next = NULL;
            }
            cout<<"\nEnter Book Info\n";
            cout<<"\nBook ID: "<<btemp->bookID;
            cin.ignore();//ignore\n
            cout<<"\nTitle: ";
            getline (cin,btemp->title);
            cout<<"Author: ";
            getline(cin,btemp->author);
            cout<<"Genre (YA/ SCI-FI/ ROMANCE/ HISTORY/ FICTION...): ";
            cin>>btemp->genre;
            cout<<"\nBook Added Successfully!\n";
        }
        void editbook()
        {
            int id, editchoice;
            if (btop == NULL)
            {
                cout<<"\nNo books in library!\n";
                return;
            }
            cout<<"\nEnter Book ID to edit: ";
            cin>>id;
            btemp = btop;//search from first boook
            while (btemp != NULL)
            {
                if (btemp->bookID == id)
                {
                    cout<<"Book found! Book Info Showing...";
                    cout<<"\n\nTitle : "<<btemp->title;
                    cout<<"\nAuthor: "<<btemp->author;
                    cout<<"\nGenre : "<<btemp->genre;

                    cout<<"\nEnter\n\t[1] to edit Title";
                    cout<<"\n\t[2] to edit Author";
                    cout<<"\n\t[3] to edit Gnere";
                    cout<<"\n\t[4] to exit";
                    cout<<"\nEnter choice: ";
                    cin>>editchoice;
                    switch (editchoice)
                    {
                        case 1:
                            cout<<"\nEnter new title : ";
                            cin.ignore();
                            getline(cin,btemp->title);//use getline to read space
                            break;
                        case 2:
                            cout<<"\nEnter new Author : ";
                            cin.ignore();
                            getline(cin,btemp->author);
                            break;
                        case 3:
                            cout<<"\nEnter new genre : ";
                            cin>>btemp->genre;
                            break;
                        case 4:
                            return;
                            break;
                        default:
                            cout<<"Invalid Enter. Please try again";
                            break;

                    }
                    cout<<"\n--Newer Book Info--";
                    cout<<"\nBook ID : "<<btemp->bookID;
                    cout<<"\nTitle   : "<<btemp->title;
                    cout<<"\nAuthor  : "<<btemp->author;
                    cout<<"\nThis book is currently ";
                    if (btemp->isavailable == 1)
                        cout<<"available!";//can borrow
                    else
                        cout<<"unavailable!";
                    return;
                }
                btemp = btemp->next;
            }
            cout<<"Book ID not found.\n";
        }
        void delbook()//delete book
        {
            int id;
            booknode *current = btop;
            booknode *prev = NULL;
    
            if (btop == NULL)
            {
                cout<<"\nNo books in library!";
                return;
            }
            cout<<"\nEnter Book ID to Delete : ";
            cin>>id;
            while (current != NULL && current->bookID != id)
            {
                prev = current;
                current = current->next;
            }
            if (current == NULL)//not found
            {
                cout<<"\nBook ID not found!\n";
                return;
            }
            if (prev == NULL && btop->bookID == id)//delete first one
            {
                btop = current->next;
                current->next = NULL;
                delete current;
            }
            else//delete middle or last
            {
                btemp = current->next;//delete last
                if (btemp == NULL)
                {
                    current->next = NULL;
                    delete current;
                    prev->next = NULL;
                }
                else//delete middle
                {
                    current->next = NULL;
                    prev->next = btemp;
                    delete current;
                }
            }
            cout<<"\nDelete successfully!";
            allbooks();
        }
        void searchbook()
        {
            string find;
            bool found = false;
            if (btop == NULL)
            {
                cout<<"\nNo books in library!\n";
                return;
            }
            cin.ignore();
            cout<<"\nEnter book title or author : ";
            getline (cin,find);

            btemp = btop;
            while (btemp != NULL)
            {
                if (btemp->title == find || btemp->author == find)
                {
                    cout<<"\nBook ID : "<< btemp->bookID;
                    cout<<"\nTitle   : "<< btemp->title;
                    cout<<"\nAuthor  : "<< btemp->author;
                    cout<<"\nGenre   : "<< btemp->genre;
                    cout<<"\nThis book is currently ";
                    if (btemp->isavailable == 1)
                        cout<<"available";
                    else
                        cout<<"unavailable";
                    cout<<"\n-----------------------------------";
                    found = true;
                }
                btemp = btemp->next;
            }
            if (!found)
                cout<<"\nNo matching book found!";
            cout<<"\nSearch Completed!";
        }
        void allbooks()
        {
            if (btop == NULL)
            {
                cout<<"\nNo books in library!\n";
                return;
            }
            cout<<"\nShowing All Books...";
            btemp = btop;
            while (btemp != NULL)
            {
                cout<<"\nBook ID : "<< btemp->bookID;
                cout<<"\nTitle   : "<< btemp->title;
                cout<<"\nAuthor  : "<< btemp->author;
                cout<<"\nGenre   : "<< btemp->genre;
                cout<<"\nThis book is currently ";
                if (btemp->isavailable == 1)//status borrow
                    cout<<"available";
                else
                    cout<<"unavailable";
                cout<<"\n----------------------------------------------------";
                btemp = btemp->next;
            }
            cout<<"\nThat's All!";
        }
        void available()
        {
            if (btop == NULL)
            {
                cout<<"\nNo books in library!\n";
                return;
            }
            cout<<"\n--Filter by available--";
            btemp = btop;
            while (btemp != NULL)
            {
                if (btemp->isavailable == 1)
                {
                    cout<<"\nBook ID : "<< btemp->bookID;
                    cout<<"\nTitle   : "<< btemp->title;
                    cout<<"\nAuthor  : "<< btemp->author;
                    cout<<"\nGenre   : "<< btemp->genre;
                    cout<<"\n-----------------------------------------";
                }
                btemp = btemp->next;
            }
            cout<<"That's All!";
        }
        
        void sortbook()//bubble sort
        {
            int sortchoice;
            booknode *nextnode;
            if (btop == NULL)
            {
                cout<<"\nNo books in library!\n";
                return;
            }
            cout<<"\nSort by : ";
            cout<<"\n\t[1] Title (A-Z)\n";
            cout<<"\n\t[2] ID (Accending)\n";
            cout<<"\nEnter choice : ";
            cin>>sortchoice;
            if (sortchoice == 1)
            {
                bool swapped;
                do{
                    swapped = false;
                    btemp = btop;
                    while (btemp->next != NULL)
                    {
                        nextnode = btemp->next;
                        if (btemp->title > nextnode->title)
                        {
                            swap (btemp ->bookID, nextnode->bookID);
                            swap (btemp ->title, nextnode->title);
                            swap (btemp ->author, nextnode->author);
                            swap (btemp ->genre, nextnode->genre);
                            swap (btemp ->isavailable, nextnode->isavailable);
                            swapped = true;
                        }
                        btemp = btemp->next;
                    }
                }while (swapped);//if anychanges then swapped = true, do while loop one more time, if not, sorting done, end do while loop
                cout<<"\nBooks sorted by Title (A-Z)!";
            }
            else if (sortchoice==2)
            {
                bool swapped;
                do{
                    swapped = false;
                    btemp = btop;
                    while (btemp->next != NULL)
                    {
                        nextnode = btemp->next;
                        if (btemp->bookID > nextnode->bookID)
                        {
                            swap (btemp ->bookID, nextnode->bookID);
                            swap (btemp ->title, nextnode->title);
                            swap (btemp ->author, nextnode->author);
                            swap (btemp ->genre, nextnode->genre);
                            swap (btemp ->isavailable, nextnode->isavailable);
                            swapped = true;
                        }
                        btemp = btemp->next;
                    }
                }while (swapped);
                cout<<"\nBooks sorted by ID!";
            }
            else
            {
                cout<<"\nInvalid choice!";
                return;
            }
            allbooks();//cout all books
        }
        void registermember()
        {
            if (mtop == NULL)
            {
                mtop = new membernode;
                mtop->memberID = ++membercount;
                mtop->next = NULL;
                mtemp = mtop;
            }
            else
            {
                mtemp = mtop;
                while (mtemp->next != NULL)
                {
                    mtemp = mtemp->next;
                }
                mtemp->next = new membernode;
                mtemp = mtemp->next;
                mtemp->memberID = ++membercount;
                mtemp->next = NULL;
            }
            cout<<"\nEnter Member Info";
            cout<<"\nMember ID      : "<<mtemp->memberID;
            cin.ignore();
            cout<<"\nName           : ";
            getline (cin,mtemp->name);
            cout<<"Contact Number : ";
            cin>>mtemp->contact;

            cout<<"Member Register Successfully!";
        }
        void displaymember()
        {
            if (mtop == NULL)
            {
                cout<<"\nNo member registered!";
                return;
            }
            else
            {
                mtemp = mtop;
                while (mtemp != NULL)
                {
                    cout<<"\nMember ID   : "<<mtemp->memberID;
                    cout<<"\nName        : "<<mtemp->name;
                    cout<<"\nContact No. : "<<mtemp->contact;
                    cout<<"\n------------------------------------------------";
                    mtemp = mtemp->next;
                }
                cout<<"\nThat's All!";
           }
        }
        void borrowbook()
        {
            int book, member, choice;
            int found = 0;
            if (btop == NULL)
            {
                cout<<"\nNo books in library!\n";
                return;
            }
            if (mtop == NULL)
            {
                cout<<"\nNo members registered!\n";
                return;
            }

            cout<<"Enter Member ID : ";
            cin>>member;
            mtemp = mtop;
            while (mtemp != NULL)
            {
                if (mtemp->memberID == member)
                {
                    found = 1;
                    break;
                }
                mtemp = mtemp->next;
            }
            if (found == 0)
            {
                cout<<"\nMember not found!";
                return;
            }
            found = 0;
            cout<<"Enter Book ID to borrow : : ";
            cin>>book;
            btemp = btop;
            while (btemp != NULL)
            {
                if (btemp->bookID == book)
                {
                    found = 1;
                    break;
                }
                btemp = btemp->next;
            }
            if (found == 0)
            {
                cout<<"\nBook ID not found!";
                return;
            }
            if (btemp->isavailable == 0)
            {
                cout<<"\nBook is currently borrowed!";
                return;
            }
            if (brtop == NULL)
            {
                brtop = new borrownode;
                brtemp = brtop;
                brtemp->next = NULL;
            }
            else
            {
                brtemp = brtop;
                while (brtemp->next != NULL)
                {
                    brtemp = brtemp->next;
                }
                brtemp->next = new borrownode;
                brtemp = brtemp->next;
                brtemp->next = NULL;
            }
            brtemp->borrowID = ++borrowcount;
            brtemp->bookID = book;
            brtemp->memberID = member;
            brtemp->isreturned = 0;//haven't return;
            btemp->isavailable = 0;

            cin.ignore();
            cout<<"Enter borrow date (DD/MM/YYYY) :";
            getline(cin,brtemp->borrowdate);
            cout<<"Enter Expected Return Date (DD/MM/YYYY) : ";
            getline (cin,brtemp->expected_returndate);
            cout<<"\nBook borrowed successfully!";
            cout<<"\n\nBorrow ID   : "<<brtemp->borrowID;
            cout<<"\nMember ID   : "<<brtemp->memberID;
            cout<<"\nBook ID     : "<<brtemp->bookID;
            cout<<"\nBook Title  : "<<btemp->title;
            cout<<"\nDue Date    : "<<brtemp->expected_returndate;
        }
        void returnbook()
        {
            int borrow, found=0;
            cout<<"Enter Borrow ID : ";
            cin>>borrow;
            brtemp = brtop;
            while (brtemp != NULL)
            {
                if (brtemp->borrowID == borrow)
                {
                    found = 1;
                    cout<<"\nBorrow ID found!";
                    break;
                }
                brtemp = brtemp->next;
            }
            if (found == 0)
            {
                cout<<"\nBorrow ID not found!";
                return;
            }
            cout<<"\nMember ID   : "<<brtemp->memberID;
            cout<<"\nBook ID     : "<<brtemp->bookID;
            cout<<"\nBorrow Date : "<<brtemp->borrowdate;
            cout<<"\nExpected Return Date : "<<brtemp->expected_returndate;
            cin.ignore();
            cout<<"\nEnter Actual Return Date (DD/MM/YYYY): ";
            getline(cin, brtemp->actual_returndate);
            btemp = btop;
            while (btemp != NULL)
            {
                if (btemp->bookID == brtemp->bookID)
                {
                    break;
                }
                btemp = btemp->next;
            }
            brtemp->isreturned = 1;
            btemp->isavailable = 1;
            cout<<"\nBook returned successfully!";

            waitnode *temp = wtop;
            while (temp != NULL)
            {
                if (temp->bookID == brtemp->bookID)
                {
                    cout<<"\nThere is someone waiting for this book!";
                    return;
                }
                temp = temp->next;

            }
        }
        void currentborrow()
        {
            bool current = false;
            if (brtop == NULL)
            {
                cout<<"\nNo borrow history!";
                return;
            }
            brtemp = brtop;
            while (brtemp != NULL)
            {
                if (brtemp->isreturned == 0)
                {
                    cout<<"\n\nBorrow ID            : "<<brtemp->borrowID;
                    cout<<"\nBook ID              : "<<brtemp->bookID;
                    cout<<"\nMember ID            : "<<brtemp->memberID;
                    cout<<"\nBorrow Date          : "<<brtemp->borrowdate;
                    cout<<"\nExpected Return Date : "<<brtemp->expected_returndate;
                    cout<<"\n----------------------------------------------------";
                    current = true;
                }
                brtemp = brtemp->next;                
            }
            if (!current)
                cout<<"\nNo current borrowing!";
            cout<<"\n--That's All!--";
            cout<<"\nPress Enter to continue...";
            cin.get();
        }
        void borrowhis()
        {
            if (brtop == NULL)
            {
                cout<<"No borrow history";
                return;
            }
            int searchby;
            int ID = 0;
            string name;

            cout<<"\n--Search borrow history--\n";
            cout<<"Search By : ";
            cout<<"\n\t[1] Member ID";
            cout<<"\n\t[2] Member Name";
            cout<<"\n\t[3] Phone Last 4 Digits";
            cout<<"\n\t[4] View All History";
            cout<<"\nEnter choice : ";
            cin>>searchby;
            
            switch (searchby)
            {
                case 1: 
                {   
                    bool hasrecord = false;
                    cout<<"Enter Memeber ID : ";
                    cin>>ID;
                    brtemp = brtop;
                    while (brtemp != NULL)
                    {
                        if (brtemp->memberID == ID)
                        {
                            cout<<"n\nBorrow ID            : "<<brtemp->borrowID;
                            cout<<"\nBook ID              : "<<brtemp->bookID;
                            cout<<"\nBorrow Date          : "<<brtemp->borrowdate;
                            if (brtemp->isreturned == 0)
                                cout<<"\nExpected Return Date : "<<brtemp->expected_returndate;
                            else
                                cout<<"\nReturened Date       :"<<brtemp->actual_returndate;
                            hasrecord = true;
                        }
                        brtemp = brtemp->next;
                    }
                    if (hasrecord == false)
                        cout<<"\nNo records found!";
                    cout<<"\nThat's All!";
                    break;
                }
                case 2:
                {
                    bool found = false;
                    cin.ignore();
                    cout<<"Enter Member Name : ";
                    getline (cin, name);
                    mtemp = mtop;
                    while (mtemp != NULL)
                    {
                        if (mtemp->name == name)
                        {
                            ID = mtemp->memberID;
                            break;
                        }
                        mtemp = mtemp->next;
                    }
                    if (ID == 0)
                    {
                        cout<<"\nMember not found!";
                        return;
                    }
                    brtemp = brtop;
                    while (brtemp != NULL)
                    {
                        if (brtemp->memberID == ID)
                        {
                            cout<<"n\nBorrow ID            : "<<brtemp->borrowID;
                            cout<<"\nBook ID              : "<<brtemp->bookID;
                            cout<<"\nBorrow Date          : "<<brtemp->borrowdate;
                            if (brtemp->isreturned == 0)
                                cout<<"\nExpected Return Date : "<<brtemp->expected_returndate;
                            else
                                cout<<"\nReturened Date       :"<<brtemp->actual_returndate;
                            found = true;
                        }
                        brtemp = brtemp->next;
                    }
                    if (found == false)
                    {
                        cout<<"\nNo records found!";
                        return;
                    }
                    break;
                }
                case 3: 
                {
                    int digits;
                    int recordfound = 0;
                    bool phonefound = false;
                    cout<<"\nEnter Last 4 digits of phone : ";
                    cin>>digits;

                    mtemp = mtop;
                    while (mtemp != NULL)
                    {
                        if (mtemp->contact % 10000 == digits)
                        {
                            recordfound = 1;
                            break;
                        }
                        mtemp = mtemp->next;
                    }
                    if (recordfound == 0)
                    {
                        cout<<"\nNo phone numbers found!";
                        return;
                    }
                    brtemp = brtop;
                    while (brtemp != NULL)
                    {
                        if (brtemp->memberID == mtemp->memberID)
                        {
                            cout<<"\nBorrow ID            : "<<brtemp->borrowID;
                            cout<<"\nBook ID              : "<<brtemp->bookID;
                            cout<<"\nBorrow Date          : "<<brtemp->borrowdate;
                            if (brtemp->isreturned == 0)
                                cout<<"\nExpected Return Date : "<<brtemp->expected_returndate;
                            else
                                cout<<"\nReturened Date       :"<<brtemp->actual_returndate;
                            phonefound = true;
                            cout<<"\n-------------------------------------------";
                        }
                        brtemp = brtemp->next;
                    }
                    cout<<"\nThat's All!";
                    break;
                }
            }
        }
        void addtowaitinglist()
        {
            int book, member;
            if (btop == NULL)
            {
                cout<<"\nNo books in library!";
                return;
            }
            cout<<"\n--Add to Queueing List--";
            cout<<"\nEnter Book ID:";
            cin>>book;
            btemp = btop;
            bool found = false;
            while (btemp != NULL)
            {
                if (btemp->bookID == book)
                {
                    found = true;
                    break;
                }
                btemp = btemp->next;
            }
            if (!found)
            {
                cout<<"\nBook not found!";
                return;
            }
            cout<<"\nEnter member ID : ";
            cin>>member;
            mtemp = mtop;
            found = false;
            while (mtemp != NULL)
            {
                if(mtemp->memberID == member)
                {
                    found = true;
                    break;
                }
                mtemp = mtemp->next;
            }
            if (!found)
            {
                cout<<"\nMember not found!";
                return;
            }
            if (btemp->isavailable == 1)
            {
                cout<<"\nThis book is available. You may borrow directly!";
                return;
            }
            if (wtop == NULL)
            {
                wtop = new waitnode;
                wrear = wtop;
            }
            else
            {
                wrear->next = new waitnode;
                wrear = wrear->next;
            }
            wrear->next = NULL;
            wrear->bookID = book;
            wrear->memberID = member;

            cout<<"\nYou have successfully added to queue!";
            waitnode *temp = wtop;
            int position = 0;
            while (temp != NULL)
            {
                if (temp->bookID == book)
                {
                    position ++;
                }
                temp = temp->next;
            }
            cout<<"\nYour position in queue of this book is (including current borrowing user): "<<position+1;
        }
        void dequeue()
        {
            int position;
            bool q = false;
            if (wtop == NULL)
            {
                cout<<"\nWaiting list is empty!";
                return;
            }
            waitnode *temp = wtop;
            wtop = wtop->next;
            temp->next = NULL;
            delete temp;
            cout<<"\nDequeue successfully!";
            cout<<"Current Queue : ";
            temp = wtop;
            while (temp != NULL)
            {
                cout<<"\nPosition  : "<<position;
                cout<<"\nBook ID : "<<temp->bookID;
                cout<<"\nMember ID : "<<temp->memberID;
                cout<<"\n--------------------------------------";
                temp = temp->next;
                q = true;
            }
            if (!q)
                cout<<"\nNo line!";
            else
                cout<<"\nThat's All!";
        }
        void viewqueue()
        {
            int position = 0;
            waitnode *temp = wtop;
            while (temp != NULL)
            {
                position++;
                cout<<"\nQueueing Position : "<<position;
                cout<<"\nBook ID: "<<temp->bookID;
                cout<<"\nMember ID : "<<temp->memberID;
                temp = temp->next;
            }
            if (position == 0)
            {
                cout<<"\nNo line.";
                return;
            }
        }

};

void managementportal(library &lib);
void publicportal(library &lib);
int stafflogin();

int main()
{
    int selectacc=0;
    library mainlibrary;
    cout<<"----------------------------------------------------------------------------\n";
    cout<<"\t\t\tWelcome to CozyReads Library\n";
    cout<<"----------------------------------------------------------------------------\n";
    do{
        cout<<"\nSelect Account\n";
        cout<<"[1] Staff Portal\n";
        cout<<"[2] Public\n";
        cout<<"[3] Exit\n";
        cout<<"Enter Selection: ";
        cin>>selectacc;
        if (selectacc==1)
        {
            int loginsuccess = stafflogin();
            if (loginsuccess == 1)
                managementportal(mainlibrary);
            else
                selectacc=-1;
        }
        else if (selectacc==2)
        {
            publicportal(mainlibrary);
        }
        else if (selectacc == 3)
        {
            cout<<"\nGoodbye!\n";
            break;
        }
        else
        {
            cout<<"Invalid Choice!\n";
            selectacc=-1;
        }

    }while (selectacc!=3);

    return 0;
    
}

int stafflogin()
{
    string username, password;
    int attempts = 3;

    cout<<"-----------------------------------------------------------\n";
    cout<<"\t\t\tStaff Login\n";
    cout<<"-----------------------------------------------------------\n";

    while (attempts>0)
    {
        cout<<"Enter Username: ";
        cin>>username;
        cout<<"Enter Password: ";
        cin>>password;

        if (username == "ADMIN_COZY" && password == "CZ001" )
        {
            cout<<"\nLogin Successful!";
            return 1;
        }
        else
        {
            attempts--;
            cout<<"\nInvalid username or password!";
            cout<<"Remaining Attempts: "<<attempts<<endl;
        }
    }
    cout<<"Locked. Returning to main menu";
    return 0;
}

void managementportal(library &lib)
{
    int choice;
    cout<<"\nGood Day!\n";
    do{
        cout<<"\n\nEnter Action\n\n";
        cout<<"BOOK MANAGEMENT:\n";
        cout<<"\t[1] Add New Book\n";
        cout<<"\t[2] Edit Book\n";
        cout<<"\t[3] Delete Book\n";
        cout<<"\t[4] View All Books\n";
        cout<<"\t[5] Search Book\n";
        cout<<"\t[6] Sort Books by Alphabet or ID\n";

        cout<<"\nMEMBER MANAGEMENT:\n";
        cout<<"\t[7] Register New Member\n";
        cout<<"\t[8] View All Members\n";
            
        cout<<"\nBORROWING:\n";
        cout<<"\t[9] Process Borrow\n";
        cout<<"\t[10] Process Return\n";
        cout<<"\t[11] View Current Borrowings\n";
        cout<<"\t[12] View Borrow History\n";
        cout<<"\t[13] Queue for books\n";
        cout<<"\t[14] Dequeue\n";
        cout<<"\t[15] View Queue\n";
        cout<<"\nEnter Choice: ";
        cin>>choice;
            
        switch (choice)
        {
            case 1:
                lib.addbook();
                break;
            case 2:
                lib.editbook();
                break;
            case 3:
                lib.delbook();
                break;
            case 4:
                lib.allbooks();
                break;
            case 5:
                lib.searchbook();
                break;
            case 6:
                lib.sortbook();
                break;
            case 7:
                lib.registermember();
                break;
            case 8:
                lib.displaymember();
                break;
            case 9:
                lib.borrowbook();
                break;
            case 10:
                lib.returnbook();
                break;
            case 11:
                lib.currentborrow();
                break;
            case 12:
                lib.borrowhis();
                break;
            case 13:
                lib.addtowaitinglist();
                break;
            case 14:
                lib.dequeue();
                break;
            case 15:
                lib.viewqueue();
                break;
            case 0:
                cout<<"\nLogged Out Successfully!\n";
                break;
            default:
                cout<<"\nInvalid Enter!";
                return;
                break;
        }
        cin.ignore();
    }while (choice!=0);
}

void publicportal(library &lib)
{
    int choice;
    do {
        cout<<"\nGood Day member!\n";
        cout<<"\t[1] Search Books\n";
        cout<<"\t[2] Browse All Books\n";
        cout<<"\t[3] View Available Books Only\n";
        cout<<"\nPlease enter action: ";
        cin>>choice;
        switch (choice)
        {
            case 1:
                lib.searchbook();
                break;
            case 2:
                lib.allbooks();
                break;
            case 3:
                lib.available();
                break;
            default:
                break;
        }
        cin.ignore();
    }while (choice == 1 || choice == 2 || choice == 3);

}