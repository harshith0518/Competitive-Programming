#include<bits/stdc++.h>
using namespace std;

class Book {
    /* Represents a book in the library */
    private:
        string isbn;
        int copiesAvailable;
        int totalCopies;

    public:
        string title;
        string author;
        /* Constructors */
        Book() {
            isbn = "ISBN";
            copiesAvailable = 0;
            totalCopies = 5;
            title = "UnknownTitle";
            author = "UnknownAuthor";
        }
        Book(string new_title,string new_author,string new_isbn,int new_copiesAvailable,int new_totalCopies) {
            isbn = new_isbn;
            copiesAvailable = new_copiesAvailable;
            totalCopies = new_totalCopies;
            title = new_title;
            author = new_author;
        }
        // Copy constructor
        Book(const Book& parentBook,string new_isbn) {
            isbn = new_isbn;
            copiesAvailable = parentBook.copiesAvailable;
            totalCopies = parentBook.totalCopies;
            title = parentBook.title;
            author = parentBook.author;
        }

        /* getters */
        string get_isbn() {
            return isbn;
        }
        int get_copiesAvailable() {
            return copiesAvailable;
        }
        int get_totalCopies() {
            return totalCopies;
        }

        /* helper functions */
        void updateCopies(int count) {
            copiesAvailable+=count;
            totalCopies+=count;
            if(copiesAvailable < 0 || totalCopies < 0) {
                copiesAvailable-=count;
                totalCopies-=count;
                cout<<"Invalid request! Count becomes negative\n";
                return;
            }
        }

        bool borrowBook() {
            if(copiesAvailable == 0) {
                cout<<"Invalid request! Copy of book not available\n";
                return false;
            }
            copiesAvailable--;
            return true;
        }

        bool returnBook() {
            if(copiesAvailable == totalCopies) {
                cout<<"Invalid request! Copy of book exceeds total copies\n";
                return false;
            }
            copiesAvailable++;
            return true;
        }

        void printDetails() {
            // cout<<"--> printing book ";
            cout<<title<<' '<<author<<'\n';
        }

};

class Member {
    private:
        string memberID;
        map<string,int> borrowedBooks;
        int totalBorrows;
        int borrowLimit;
    public:
        string name;

        /* Constructors */
        Member(string new_id,string new_name,int new_borrowLimit=3) {
            memberID = new_id;
            name = new_name;
            totalBorrows = 0;
            borrowLimit = new_borrowLimit;
        }

            /* getters */
        string get_memberID() {
            return memberID;
        }

        /* helper functions */
        bool borrowBook(Book &book) {
            if(book.borrowBook()) {
                if(totalBorrows == borrowLimit) {
                    book.returnBook();
                    cout<<"Invalid request! Borrow limit exceeded\n";
                    return false;
                }
                totalBorrows++;
                borrowedBooks[book.get_isbn()]++;
                return true;
            }
            return false;
        }

        bool returnBook(Book &book) {
            if(book.returnBook()) {
                if(borrowedBooks[book.get_isbn()] == 0) {
                    book.borrowBook();
                    cout<<"Invalid request! Book not borrowed\n";
                    return false;
                }
                totalBorrows--;
                borrowedBooks[book.get_isbn()]--;
                return true;
            }
            
            return false;
        }
        void printDetails() {
            for(auto it:borrowedBooks) {
                if(it.second > 0) cout<<memberID<<' '<<name<<' '<<it.first<<' '<<it.second<<'\n';
            }
        }
};


class Library {
    private:
        vector<Book> books;
        vector<Member> members;
    public:
        /* helper functions which mostly links to the functions of Book and Member */
        bool addBook(Book &new_book) {
            for(auto &it:books) {
                if(it.get_isbn() == new_book.get_isbn()) {
                    cout<<"Invalid request! Book with same isbn already exists\n";
                    return false;
                }
            }
            books.push_back(new_book);
            return true;
        }
        bool registerMember(Member &new_member) {
            for(auto &it:members) {
                if(it.get_memberID() == new_member.get_memberID()) {
                    cout<<"Invalid request! Member with same id already exists\n";
                    return false;
                }
            }
            members.push_back(new_member);
            return true;
        }

        bool borrowBook(string memberID,string isbn) {
            for(auto &it:members) {
                if(it.get_memberID() == memberID) {
                    for(auto &book:books)
                    {
                        if(book.get_isbn() == isbn) return it.borrowBook(book);
                    }
                }
            }
            return false;
        }
        bool returnBook(string memberID,string isbn) {
            for(auto &it:members) {
                if(it.get_memberID() == memberID) {
                    for(auto &book:books)
                    {
                        if(book.get_isbn() == isbn) return it.returnBook(book);
                    }
                }
            }
            return false;
        }

        void printLibraryDetails() {
            for(auto it:books) {
                cout<<it.title<<' '<<it.author<<' '<<it.get_copiesAvailable()<<'\n';
            }
            for(auto it:members) {
                cout<<it.get_memberID()<<' '<<it.name<<'\n';
            }
        }

        Book getBook(string isbn) {
            for(auto &it:books) {
                if (it.get_isbn() == isbn) {
                    return it;
                }
            }
            return Book();
        }

        void updateBookCount(string isbn,int count) {
            for(auto &it:books) {
                if(it.get_isbn() == isbn) {
                    it.updateCopies(count);
                }
            }
        }

        void printBook(string isbn) {
            for(auto &it:books) {
                if(it.get_isbn() == isbn) it.printDetails();
            }
        }
        void printMember(string memberID) {
            for(auto &it:members) {
                if(it.get_memberID() == memberID) it.printDetails();
            }
        }

};


int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);

    Library library;

    string inp;

    while (cin >> inp && inp != "Done") {
        if(inp == "Book") {
            string prefix;
            cin>>prefix;
            if(prefix == "None") {
                Book new_book;
                library.addBook(new_book);
            }
            else if(prefix == "ExistingBook") {
                string old_isbn,new_isbn;
                cin>>old_isbn>>new_isbn;
                Book new_book(library.getBook(old_isbn),new_isbn);
                library.addBook(new_book);
            }
            else {
                string author,isbn;
                int copiesAvailable,totalCopies;
                cin>>author>>isbn>>copiesAvailable>>totalCopies;
                Book new_book(prefix,author,isbn,copiesAvailable,totalCopies);
                library.addBook(new_book);
            }
        }
        else if(inp == "UpdateCopiesCount") {
            string isbn;
            int count;
            cin>>isbn>>count;
            library.updateBookCount(isbn,count);
        }
        else if(inp == "Member") {
            string prefix;
            cin>>prefix;
            if(prefix == "NoBorrowLimit") {
                string name,memberID;
                cin>>memberID>>name;
                Member new_member(memberID,name);
                library.registerMember(new_member);
            }
            else {
                string name;
                int borrowLimit;
                cin>>name>>borrowLimit;
                Member new_member(prefix,name,borrowLimit);
                library.registerMember(new_member);
            }
        }
        else if(inp == "Borrow") {
            string memberID,isbn;
            cin>>memberID>>isbn;
            library.borrowBook(memberID,isbn);
        }
        else if(inp == "Return") {
            string memberID,isbn;
            cin>>memberID>>isbn;
            library.returnBook(memberID,isbn);
        }
        else if(inp == "PrintBook") {
            string isbn;
            cin>>isbn;
            library.printBook(isbn);
        }
        else if(inp == "PrintMember") {
            string memberID;
            cin>>memberID;
            library.printMember(memberID);
        }
        else {
            library.printLibraryDetails();
        }
    }

}