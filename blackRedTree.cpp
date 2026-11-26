#include <iostream>
#include <sstream>
#include <type_traits>
#include <algorithm>
#include <string>
#include <chrono>

template <typename T>
class Node{

    public:

        Node<T>* left;
        Node<T>* right;
        Node<T>* parent;
        bool color;         //0 is red, 1 is black
        T value;

        Node(T value){

            this->parent = nullptr;
            this->left = nullptr;
            this->right = nullptr;
            this->color = 0;
            this->value = value;
        }
};

template <typename T>
class Tree{

    public:

        Node<T>* root;
        int size;

        Tree(){

            this->root = nullptr;
            this->size = 0;
        }

        ~Tree(){

            clearTree();
        }

        void leftRotate(Node<T>* x){

            Node<T>* y = x->right;

            x->right = y->left;

            if(y->left != nullptr){
                y->left->parent = x;
            }

            y->parent = x->parent;

            if(x->parent == nullptr){
                root = y;
            }
            else if(x == x->parent->left){
                x->parent->left = y;
            }
            else{
                x->parent->right = y;
            }
            y->left = x;
            x->parent = y;
        }

        void rightRotate(Node<T>* x){

            Node<T>* y = x->left;

            x->left = y->right;

            if(y->right != nullptr){
                y->right->parent = x;
            }

            y->parent = x->parent;

            if(x->parent == nullptr){
                root = y;
            }
            else if(x == x->parent->right){
                x->parent->right = y;
            }
            else{
                x->parent->left = y;
            }
            y->right = x;
            x->parent = y;
        }


        void add(T value){

            Node<T>* newNode = new Node(value);
            Node<T>* y = nullptr;
            Node<T>* x = root;

            
            while(x != nullptr){
                y = x;
                int result = compare(value, x->value);

                if(result < 0){
                    x = x->left;
                }
                else if(result > 0){
                    x = x->right;
                }
                else{
                    if constexpr(std::is_pointer_v<T>){
                        delete newNode->value;
                    }
                    delete newNode;
                    return;
                }
            }

            newNode->parent = y;

            if(y == nullptr){
                root = newNode;
            }
            else if(compare(value, y->value) < 0){
                y->left = newNode;
            }
            else{
                y->right = newNode;
            }

            newNode->left = nullptr;
            newNode->right = nullptr;
            newNode->color = 0;
            addFixup(newNode);
            size++;
        }

        void addFixup(Node<T>* newNode){

            Node<T>* y = nullptr;

            while(newNode->parent != nullptr && newNode->parent->color == 0){

                if(newNode->parent == newNode->parent->parent->left){
                    y = newNode->parent->parent->right;

                    if(y != nullptr && y->color == 0){
                        newNode->parent->color = 1;
                        y->color = 1;
                        newNode->parent->parent->color = 0;
                        newNode = newNode->parent->parent;
                    }
                    else{
                        if(newNode == newNode->parent->right){
                           newNode = newNode->parent;
                           leftRotate(newNode);
                        }
                        newNode->parent->color = 1;
                        newNode->parent->parent->color = 0;
                        rightRotate(newNode->parent->parent);
                    }
                }
                else{
                    y = newNode->parent->parent->left;

                    if(y != nullptr && y->color == 0){
                        newNode->parent->color = 1;
                        y->color = 1;
                        newNode->parent->parent->color = 0;
                        newNode = newNode->parent->parent;
                    }
                    else{
                        if(newNode == newNode->parent->left){
                            newNode = newNode->parent;
                            rightRotate(newNode);
                        }
                        newNode->parent->color = 1;
                        newNode->parent->parent->color = 0;
                        leftRotate(newNode->parent->parent);
                    } 
                }
            }
            root->color = 1;
        }

        void PreOrder(Node<T>* x, std::ostream& ss, int &howMany){

            if(x == nullptr || howMany <= 0){ return; }

                if constexpr(std::is_pointer_v<T>){
                    if(x->color == 0){
                        ss << "\033[0;31m" << *x->value << "\033[0m" << " ";
                    }
                    else{
                        ss << "\033[0;90m\033[47m" << *x->value << "\033[0m" << " ";
                    }
                }
                else{
                    if(x->color == 0){
                        ss << "\033[0;31m" << x->value << "\033[0m" << " ";
                    }
                    else{
                        ss << "\033[0;90m\033[47m" << x->value << "\033[0m" << " ";
                    }
                }

                howMany--;
                PreOrder(x->left, ss, howMany);
                PreOrder(x->right, ss, howMany);
        }

        std::string treeToString(int howMany){

            std::ostringstream ss;
            std::cout << "Preorder: ";
            PreOrder(root, ss, howMany);
            return ss.str();
        }

        void InOrder(Node<T>* x){

            if(x != nullptr){
                if constexpr(std::is_pointer_v<T>){
                    InOrder(x->left);
                    std::cout << *x->value << " ";
                    InOrder(x->right);
                }
                else{
                    InOrder(x->left);
                    std::cout << x->value << " ";
                    InOrder(x->right);
                }
            }
        }

        int heightTree(Node<T>* x){

            if(x == nullptr){
                return -1;
            }

            int leftHeight = heightTree(x->left);
            int rightHeight = heightTree(x->right);

            return std::max(leftHeight, rightHeight) + 1;
        }

        void removeAll(Node<T>* x){

            if(x != nullptr){
                removeAll(x->left);
                removeAll(x->right);
                if constexpr(std::is_pointer_v<T>){
                    delete x->value;
                }
                delete x;
            }
        }

        void clearTree(){

            removeAll(root);
            root = nullptr;
            size = 0;
        }

        int compare(T x, T y){

            if constexpr(std::is_pointer_v<T>){
                if(*x < *y){ return -1; }
                if(*x > *y){ return 1; }
            }
            else{
                if(x < y){ return -1; }
                if(x > y){ return 1; }
            }
            return 0;
        }

        Node<T>* findElement(T target){

            Node<T>* temp = root;
            
            while(temp != nullptr){

                int result = compare(target, temp->value);

                if(result == 0){
                    return temp;
                }
                else if(result < 0){
                    temp = temp->left;
                }
                else{
                    temp = temp->right;
                }
            }
            return nullptr;     
        }
};

struct someObject{

    int field1;
    char field2;

    someObject() = default;

    someObject(int field1, char field2)
                : field1(field1), field2(field2) {}

    bool operator<(const someObject& other) const{
        return field1 < other.field1;
    }

    bool operator>(const someObject& other) const{
        return field1 > other.field1;
    }

    bool operator!=(const someObject& other) const{
        return field1 != other.field1;
    }

    bool operator==(const someObject& other) const{
        return field1 == other.field1;
    }

};

std::ostream& operator<<(std::ostream& os, const someObject& so){
    return os << so.field1 << so.field2;
}

int main(){

    std::cout << "---Tree with pointers on objects---" << std::endl;
    Tree<someObject*>* t3 = new Tree<someObject*>;

    auto start = std::chrono::steady_clock::now();

    for(int i = 0; i < 100000; i++){
        int randomNumber = rand() % 100000;
        char randomChar = 'a' + rand() % 26;
        someObject* so_ptr = new someObject(randomNumber, randomChar);
        t3->add(so_ptr);
    }

    auto stop = std::chrono::steady_clock::now();

    double totalTime = std::chrono::duration<double, std::milli>(stop - start).count();
    double averageTime = totalTime / 100000;

    int hits = 0;
    auto start2 = std::chrono::steady_clock::now();

    for(int i = 0; i < 10000; i++){
        int randomNumber = rand() % 100000;
        char randomChar = 'a' + rand() % 26;
        someObject* so = new someObject(randomNumber, randomChar);
        Node<someObject*>* result = t3->findElement(so);
        if(result != nullptr){
            hits++;
        }
        delete so;
    }
    auto stop2 = std::chrono::steady_clock::now();
    double totalTime2 = std::chrono::duration<double, std::milli>(stop2 - start2).count();
    double averageTime2 = totalTime2 / 100000;

    std::cout << t3->treeToString(15) << "height: " << t3->heightTree(t3->root) << " size: " << t3->size << "\ntotal time: " << totalTime << "\naverage time: " << averageTime << std::endl;
    std::cout << "hits: " << hits << "\ntotal time of hits: " << totalTime2 << "\naverage time of hits: " << averageTime2 << std::endl;

    std::cout << "\n---Tree with objects---" << std::endl;
    Tree<someObject>* t2 = new Tree<someObject>;

    someObject so1 = someObject(5, 'a');
    someObject so2 = someObject(10, 'a');
    someObject so3 = someObject(16, 'a');
    someObject so4 = someObject(1, 'a');
    someObject so5 = someObject(2, 'a');
    someObject so6 = someObject(13, 'a');
    someObject so7 = someObject(14, 'a');
    someObject so8 = someObject(11, 'a');

    t2->add(so1);
    t2->add(so2);
    t2->add(so3);
    t2->add(so4);
    t2->add(so5);
    t2->add(so6);
    t2->add(so7);
    t2->add(so8);

    std::cout << t2->treeToString(9) << "height: " << t2->heightTree(t2->root) << " size: " << t2->size << std::endl;
    delete t2;

    std::cout << "\n---Tree with ints---" << std::endl;
    Tree<int>* t = new Tree<int>;

    t->add(41);
    t->add(38);
    t->add(31);
    t->add(12);
    t->add(19);
    t->add(8);
    std::cout << t->treeToString(9) << "height: " << t->heightTree(t->root) << " size: " << t->size << std::endl;
    delete t;

    return 0;
}