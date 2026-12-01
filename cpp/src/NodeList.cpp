#include<iostream>
#include<string>
#include<utility>
#include<initializer_list>
#include<cstddef>

template<typename T>
class NodeList{
    private:
        struct Node{
            T val;
            Node* next;
            
            Node():val(),next(nullptr){}
            Node(const T& v):val(v),next(nullptr){}
            Node(T&& v):val(std::move(v)),next(nullptr){}
        };
        Node* head;
        std::size_t _size;

    public:
        NodeList():head(nullptr),_size(0){}

        NodeList(std::initializer_list<T> l){
            _size=l.size();
            Node prev;
            Node* curr=&prev;
            for(const T& val:l) curr=curr->next=new Node(val);
            head=prev.next;
        }

        NodeList(const NodeList& nl){
            _size=nl._size;
            if(_size==0){
                head=nullptr;
                return ;
            }
            Node* curr1=nl.head;
            Node* curr2=head=new Node(curr1->val);
            while(curr1=curr1->next) curr2=curr2->next=new Node(curr1->val);
        }

        NodeList(NodeList&& nl) noexcept{
            _size=nl._size;
            head=nl.head;
            nl._size=0;
            nl.head=nullptr;
        }

        ~NodeList() noexcept{
            clear();
        }

        void clear() noexcept{
            Node* curr=head;
            while(head){
                curr=head->next;
                delete head;
                head=curr;
            }
            _size=0;
        }
        
        NodeList copy() const{
            return NodeList(*this);
        }

        std::size_t size() const noexcept{
            return _size;
        }

        friend std::ostream& operator<<(std::ostream& os,const NodeList& nl){
            if(nl._size==0) return os<<"NodeList{}";
            Node* curr=nl.head;
            os<<"NodeList{"<<curr->val;
            while(curr->next){
                curr=curr->next;
                os<<","<<curr->val;
            }
            return os<<"}";
        }

        NodeList& operator=(const NodeList& nl){
            if(this==&nl) return *this;
            return (*this)=nl.copy();
        }

        NodeList& operator=(NodeList&& nl) noexcept{
            if(this==&nl) return *this;
            clear();
            _size=nl._size;
            head=nl.head;
            nl._size=0;
            nl.head=nullptr;
            return *this;
        }

        bool operator==(const NodeList& nl) const{
            if(_size!=nl._size) return false;
            Node* curr1=head;
            Node* curr2=nl.head;
            while(curr1){
                if(curr1->val!=curr2->val) return false;
                curr1=curr1->next;
                curr2=curr2->next;
            }
            return true;
        }

        bool operator==(const NodeList& nl) const{
            return !(*this==nl);
        }
};