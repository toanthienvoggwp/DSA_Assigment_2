// NOTE: Per assignment rules, only this single include is allowed here.
#include "VectorStore.h"

// =====================================
// Helper functions
// =====================================

// Helper function to print n spaces for tree visualization
void printNSpace(int n) {
    for (int i = 0; i < n; i++) {
        cout << " ";
    }
}

// =====================================
// AVLTree<K, T> implementation
// =====================================

template <class K, class T>
void AVLTree<K, T>::printTreeStructure() const {
    int height = this->getHeight();
		if (this->root == NULL)
		{
			cout << "NULL\n";
			return;
		}
		queue<AVLNode *> q;
		q.push(root);
		AVLNode *temp;
		int count = 0;
		int maxNode = 1;
		int level = 0;
		int space = pow(2, height);
		printNSpace(space / 2);
		while (!q.empty())
		{
			temp = q.front();
			q.pop();
			if (temp == NULL)
			{
				cout << " ";
				q.push(NULL);
				q.push(NULL);
			}
			else
			{
				cout << temp->data;
				q.push(temp->pLeft);
				q.push(temp->pRight);
			}
			printNSpace(space);
			count++;
			if (count == maxNode)
			{
				cout << endl;
				count = 0;
				maxNode *= 2;
				level++;
				space /= 2;
				printNSpace(space / 2);
			}
			if (level == height)
				return;
		}
}


//TODO: Implement all AVLTree<K, T> methods here
template<class K, class T>
AVLTree<K,T>::AVLTree()
{
    this->root = nullptr;
}


template<class K, class T>
AVLTree<K,T>::~AVLTree()
{
    clear();
}


template<class K, class T>
typename AVLTree<K, T>::AVLNode *AVLTree<K, T>::rotateRight(AVLTree<K, T>::AVLNode *&node)
{
    //space
    AVLNode *newroot = node->pLeft;

    node->pLeft = newroot->pRight;
    newroot->pRight = this->root;

    return newroot;

}


template<class K, class T>
typename AVLTree<K, T>::AVLNode *AVLTree<K, T>::rotateLeft(AVLTree<K, T>::AVLNode *&node)
{
    //space
    AVLNode *newroot = node->pRight;

    node->pRight = newroot->pLeft;
    newroot->pLeft = this->root;

    return newroot;
}


template<class K, class T>
typename AVLTree<K, T>::AVLNode *AVLTree<K, T>::rotateLR(AVLTree<K, T>::AVLNode *&node)
{
    node->pLeft = rotateLeft(node->pLeft);
    return rotateRight(node);
}


template<class K, class T>
typename AVLTree<K, T>::AVLNode *AVLTree<K, T>::rotateRL(AVLTree<K, T>::AVLNode *&node)
{
    node->pRight = rotateRight(node->pRight);
    return rotateLeft(node);
}


template<class K, class T>
void AVLTree<K, T>::clearHelper(AVLTree<K, T>::AVLNode *node)
{
    //space
    if(!node) return;

    clearHelper(node->pLeft);
    clearHelper(node->pRight);
    delete node;
}


template<class K, class T>
bool AVLTree<K, T>::contains(const K& key) const
{
    if(!root) return false;

    AVLNode *current = this->root;

    while(current)
    {
        if(key < current->key) current = current->pLeft;
        else if(key > current->key) current = current->pRight;
        else return true;
    }

    return false;
}


template<class K, class T>
bool AVLTree<K, T>::empty() const
{
    return !this->root;
}


template<class K, class T>
void AVLTree<K,T>::insert(const K& key, const T& value)
{
    bool taller = false;
    this->root = insertHelper(this->root, key, value, taller);
}


template<class K, class T>
int AVLTree<K, T>::getHeight() const
{
    return getHeightHelper(this->root);
}


template<class K, class T>
int AVLTree<K,T>::getSize() const
{
    return getSizeHelper(this->root);
}


template<class K, class T>
int AVLTree<K,T>::getHeightHelper(AVLNode *node) const
{
    if(!node) return 0;
    return 1 + max(getHeightHelper(node->pLeft), getHeightHelper(node->pRight));
}


template<class K, class T>
int AVLTree<K, T>::getSizeHelper(AVLTree<K, T>::AVLNode *node) const
{
    if(!node) return 0;
    return 1 + getSizeHelper(node->pLeft) + getSizeHelper(node->pRight);
}


template<class K, class T>
int AVLTree<K, T>::getBalance(AVLTree<K, T>::AVLNode *node)
{
    if(!node) return 0;
    return getHeightHelper(node->pLeft) - getHeightHelper(node->pRight);
}


template<class K, class T>
typename AVLTree<K, T>::AVLNode *AVLTree<K, T>::maxAVLNode(AVLTree<K, T>::AVLNode *node)
{
    AVLNode *current = node;

    while(!current->pRight)
    {
        current = current->pRight;
    }

    return current;
}


template<class K, class T>
typename AVLTree<K, T>::AVLNode *AVLTree<K, T>::removeHelper(AVLTree<K, T>::AVLNode *node, const K &key)
{
    if(!node) return node;

    if(key < node->key) node->pLeft = removeHelper(node->pLeft, key);

    else if(key > node->key) node->pRight = removeHelper(node->pRight, key);

    else
    {
        if(!node->pLeft || !node->pRight)
        {
            AVLNode *temp = node->pLeft ? node->pLeft : node->pRight;

            if(!temp)
            {
                temp = node;
                node = nullptr;
            }
            else *node = *temp;
            free(temp);
        }
        else
        {
            AVLNode *temp = maxAVLNode(node->pLeft);
            node->data = temp->data;
            node->pLeft = removeHelper(node->pLeft, key);
        }
    }

    if(!node) return node;

    int balanceval = getBalance(node);

    if(balanceval > 1 && getBalance(node->pLeft) >= 0) return rotateRight(node);

    if(balanceval > 1 && getBalance(node->pLeft) < 0) return rotateLR(node);

    if(balanceval < -1 && getBalance(node->pRight) <= 0) return rotateLeft(node);

    if(balanceval < -1 && getBalance(node->pRight) > 0) return rotateRL(node);

    return node;
}


template<class K, class T>
void AVLTree<K,T>::remove(const K &key)
{
    //space
    this->root = removeHelper(root, key);
}


template<class K, class T>
void AVLTree<K,T>::clear()
{
    clearHelper(this->root);
    this->root = nullptr;
}


template<class K, class T>
void AVLTree<K, T>::inorderTraversal(void (*action)(const T &)) const
{
    //space
    Inorder(this->root, action);
}


template<class K, class T>
void AVLTree<K, T>::Inorder(AVLTree<K, T>::AVLNode *node, void (*action)(const T &)) const
{
    if(!node) return;

    Inorder(node->pLeft, action);
    action(node->data);
    Inorder(node->pRight, action);
}


template<class K, class T>
typename AVLTree<K, T>::AVLNode *AVLTree<K, T>::insertHelper(AVLTree<K, T>::AVLNode *node, const K &key, const T &value, bool &taller)
{
    if(!node)
    {
        taller = true;
        return new AVLNode(key, value);
    }

    //add left subtree
    if(key < node->key)
    {
        node->pLeft = insertHelper(node->pLeft, key, value, taller);
        if(taller)
        {
            switch(node->balance)
            {
                case LH: //left heavy
                    if(node->pLeft->balance == LH)
                    {
                        node = rotateRight(node);
                        node->balance = EH;
                        node->pRight->balance = EH;
                    }
                    else
                    {
                        int leftRightBalance = node->pLeft->pRight->balance;
                        node = rotateLR(node);

                        if(leftRightBalance == LH)
                        {
                            node->balance = EH;
                            node->pLeft->balance = EH;
                            node->pRight->balance = RH;
                        }
                        else if(leftRightBalance == RH)
                        {
                            node->balance = EH;
                            node->pLeft->balance = LH;
                            node->pRight->balance = EH;
                        }
                        else
                        {
                            node->balance = EH;
                            node->pLeft->balance = EH;
                            node->pRight->balance = EH;
                        }
                    }
                
                taller = false;
                break;

                case EH:
                    node->balance = LH;
                    taller = true;
                    break;
                case RH:
                    node->balance = EH;
                    taller = false;
                    break;
                default:
                    break;
            }
        }
    }

    else if(key > node->key)
    {
        node->pRight = insertHelper(node->pRight, key, value, taller);
        if(taller)
        {
            switch(node->balance)
            {
                case LH:
                    node->balance = EH;
                    taller = false;
                    break;
                case EH:
                    node->balance = RH;
                    taller = true;
                    break;
                case RH:
                    if(node->pRight->balance == RH)
                    {
                        node = rotateLeft(node);
                        node->balance = EH;
                        node->pLeft->balance = EH;
                    }
                    else
                    {
                        int rightLeftBalance = node->pRight->pLeft->balance;
                        node = rotateRL(node);

                        if(rightLeftBalance == RH)
                        {
                            node->balance = EH;
                            node->pLeft->balance = LH;
                            node->pRight->balance = EH;
                        }
                        else if(rightLeftBalance == LH)
                        {
                            node->balance = EH;
                            node->pLeft->balance = EH;
                            node->pRight->balance = RH;
                        }
                        else
                        {
                            node->balance = EH;
                            node->pLeft->balance = EH;
                            node->pRight->balance = EH;
                        }
                    }
                taller = false;
                break;
                default:
                    break;
            }
        }
    }

    else taller = false;

    return node;
}
// =====================================
// RedBlackTree<K, T> implementation
// =====================================

template <class K, class T>
void RedBlackTree<K, T>::printTreeStructure() const {
    if (this->root == nullptr) {
        cout << "NULL\n";
        return;
    }
    
    queue<RBTNode*> q;
    q.push(root);
    RBTNode* temp;
    int count = 0;
    int maxNode = 1;
    int level = 0;
    
    // Calculate tree height for spacing
    int height = 0;
    queue<RBTNode*> heightQ;
    heightQ.push(root);
    while (!heightQ.empty()) {
        int size = heightQ.size();
        height++;
        for (int i = 0; i < size; i++) {
            RBTNode* node = heightQ.front();
            heightQ.pop();
            if (node->left) heightQ.push(node->left);
            if (node->right) heightQ.push(node->right);
        }
    }
    
    int space = pow(2, height);
    printNSpace(space / 2);
    
    while (!q.empty()) {
        temp = q.front();
        q.pop();
        
        if (temp == nullptr) {
            cout << "NULL";
            q.push(nullptr);
            q.push(nullptr);
        } else {
            // Print node data and color as tuple: (data, color)
            cout << "(" << temp->data << ",";
            if (temp->color == RED) {
                cout << "R)";
            } else {
                cout << "B)";
            }
            
            q.push(temp->left);
            q.push(temp->right);
        }
        
        printNSpace(space);
        count++;
        
        if (count == maxNode) {
            cout << endl;
            count = 0;
            maxNode *= 2;
            level++;
            space /= 2;
            printNSpace(space / 2);
        }
        
        if (level == height) {
            return;
        }
    }
}

//TODO: Implement all other RedBlackTree<K, T> methods here
template<class K, class T>
RedBlackTree<K, T>::RBTNode::RBTNode(const K &key, const T &value)
: key(key), data(value), left(nullptr), right(nullptr), parent(nullptr), color(RED) {}


template<class K, class T>
void RedBlackTree<K, T>::RBTNode::recolorToRed()
{
    color = RED;
}


template<class K, class T>
void RedBlackTree<K,T>::RBTNode::recolorToBlack()
{
    color = BLACK;
}


template<class K, class T>
RedBlackTree<K, T>::RedBlackTree()
{
    this->root = nullptr;
}


template<class K, class T>
RedBlackTree<K,T>::~RedBlackTree()
{
    clear();
}


template<class K, class T>
bool RedBlackTree<K, T>::contains(const K &key) const
{
    if(!this->root) return false;

    RBTNode *current = this->root;

    while(current)
    {
        if(key > current->key) current = current->right;

        else if(key < current->key) current = current->left;

        else return true;
    }
    return false;
}


template<class K, class T>
bool RedBlackTree<K,T>::empty() const
{
    return !this->root;
}


template<class K, class T>
typename RedBlackTree<K, T>::RBTNode *RedBlackTree<K, T>::find(const K &key) const
{
    RBTNode *current = this->root;

    while(current)
    {
        if(key > current->key) current = current->right;

        else if(key < current->key) current = current->left;

        else return current;
    }

    return nullptr;
}


template<class K, class T>
void RedBlackTree<K,T>::clear()
{
    clearHelper(this->root);
    this->root = nullptr;
}


template<class K, class T>
void RedBlackTree<K,T>::clearHelper(RBTNode *node)
{
    if(!node) return;

    clearHelper(node->left);
    clearHelper(node->right);

    delete node;
    node = nullptr;
}


template<class K, class T>
int RedBlackTree<K,T>::size() const
{
    if(this->empty()) return 0;

    queue<RBTNode*> q;
    int count = 0;
    q.push(this->root);

    while(!q.empty())
    {
        RBTNode *temp = q.front();
        q.pop();
        count++;

        if(temp->left) q.push(temp->left);
        if(temp->right) q.push(temp->right);
    }

    return count;
}


template<class K, class T>
void RedBlackTree<K, T>::rotateLeft(RedBlackTree<K, T>::RBTNode *node)
{
    RBTNode *y = node->right;
    node->right = y->left;

    if(y->left) y->left->parent = node;

    y->parent = node->parent;

    if(!node->parent) this->root = y;

    else if(node == node->parent->left) node->parent->left = y;

    else node->parent->right = y;

    y->left = node;
    node->parent = y;
}


template<class K, class T>
void RedBlackTree<K, T>::rotateRight(RedBlackTree<K, T>::RBTNode *y)
{
    RBTNode* x = y->left;        // x là con trái
    y->left = x->right;          // chuyển cây con phải của x sang làm con trái của y
    if (x->right)
        x->right->parent = y;

    x->parent = y->parent;       
    if (!y->parent) this->root = x;

    else if (y == y->parent->right) y->parent->right = x;

    else y->parent->left = x;

    x->right = y;                
    y->parent = x;
}


template<class K, class T>
typename RedBlackTree<K, T>::RBTNode *RedBlackTree<K, T>::lowerBoundNode(const K &key) const
{
    RBTNode *result = nullptr;

    RBTNode *current = this->root;

    while(current)
    {
        if(key <= current->key)
        {
            result = current;
            current = current->left;
        }
        else current = current->right;
    }
    
    return result;
}


template<class K, class T>
typename RedBlackTree<K, T>::RBTNode *RedBlackTree<K, T>::upperBoundNode(const K &key) const
{
    RBTNode *result = nullptr;

    RBTNode *current = this->root;

    while(current)
    {
        if(key < current->key)
        {
            result = current;
            current = current->left;
        }
        else current = current->right;
    }

    return result;
}


template<class K, class T>
typename RedBlackTree<K, T>::RBTNode *RedBlackTree<K, T>::lowerBound(const K &key, bool &found) const
{
    RBTNode *node = this->lowerBoundNode(key);
    (node) ? (found = true) : (found = false);

    return node;
}


template<class K, class T>
typename RedBlackTree<K, T>::RBTNode *RedBlackTree<K, T>::upperBound(const K &key, bool &found) const
{
    RBTNode *node = this->upperBoundNode(key);
    (node) ? (found = true) : (found = false);

    return node;
}


// function insert(key, value):
//     node ← root
//     parent ← nullptr

//     // Step 1: Tìm vị trí để chèn
//     while node ≠ nullptr:
//         if key == node.key:
//             // Key đã tồn tại, không làm gì cả
//             return
//         else if key < node.key:
//             parent ← node
//             node ← node.left
//         else:
//             parent ← node
//             node ← node.right

//     // Step 2: Tạo node mới, mặc định màu ĐỎ
//     newNode ← new RBTNode(key, value)
//     newNode.color ← RED
//     newNode.parent ← parent
//     newNode.left ← nullptr
//     newNode.right ← nullptr

//     // Step 3: Gắn node mới vào cây
//     if parent == nullptr:
//         root ← newNode
//     else if key < parent.key:
//         parent.left ← newNode
//     else:
//         parent.right ← newNode

//     // Step 4: Gọi hàm sửa lỗi để duy trì tính chất Red-Black Tree
//     fixInsert(newNode)


template<class K, class T>
void RedBlackTree<K,T>::insert(const K &key, const T &value)
{
    RBTNode *current = this->root;
    RBTNode *tempparent = nullptr;

    while(current)
    {
        if(key == current->key) return;
        else if(key < current->key)
        {
            tempparent = current;
            current = current->left;
        }
        else
        {
            tempparent = current;
            current = current->right;
        }
    }

    RBTNode *newnode = new RBTNode(key, value);
    newnode->parent = tempparent;
    if(!tempparent)
    {
        this->root = newnode;
    }
    else if(key < tempparent->key)
    {
        tempparent->left = newnode;
    }
    else tempparent->right = newnode;

    insertFixing(newnode);
}


// function insertFixing(z):
//     while z is not root and z.parent.color == RED:
//         if z.parent is the left child of z.grandparent:
//             y = z.grandparent.right   // uncle node

//             if y is not null and y.color == RED:        // Case 1: uncle is red
//                 z.parent.color = BLACK
//                 y.color = BLACK
//                 z.grandparent.color = RED
//                 z = z.grandparent                       // move up and check again

//             else:
//                 if z is the right child of z.parent:     // Case 2: z is right child
//                     z = z.parent
//                     rotateLeft(z)

//                 // Case 3: z is left child
//                 z.parent.color = BLACK
//                 z.grandparent.color = RED
//                 rotateRight(z.grandparent)

//         else: // symmetric case (z.parent is right child)
//             y = z.grandparent.left   // uncle node

//             if y is not null and y.color == RED:         // Case 1: uncle is red
//                 z.parent.color = BLACK
//                 y.color = BLACK
//                 z.grandparent.color = RED
//                 z = z.grandparent

//             else:
//                 if z is the left child of z.parent:      // Case 2: z is left child
//                     z = z.parent
//                     rotateRight(z)

//                 // Case 3: z is right child
//                 z.parent.color = BLACK
//                 z.grandparent.color = RED
//                 rotateLeft(z.grandparent)

//     root.color = BLACK

template<class K, class T>
void RedBlackTree<K,T>::insertFixing(RBTNode *node)
{
    while(node != this->root && node->parent->color == RED)
    {
        if(node->parent == node->parent->parent->left)
        {
            RBTNode *temp = node->parent->parent->right;

            if(temp && temp->color == RED)
            {
                node->parent->color = BLACK;
                temp->color = BLACK;
                node->parent->parent->color = RED;
                node = node->parent->parent;
            }

            else
            {
                if(node == node->parent->right)
                {
                    node = node->parent;
                    rotateLeft(node);
                }
                if(node == node->parent->left)
                {
                    node->parent->color = BLACK;
                    node->parent->parent->color = RED;
                    rotateRight(node->parent->parent);
                }
            }
        }

        else
        {
            RBTNode *temp = node->parent->parent->left;

            if(temp && temp->color == RED)
            {
                node->parent->color = BLACK;
                temp->color = BLACK;
                node->parent->parent->color = RED;
                node = node->parent->parent;
            }

            else
            {
                if(node == node->parent->left)
                {
                    node = node->parent;
                    rotateRight(node);
                }
                if(node == node->parent->right)
                {
                    node->parent->color = BLACK;
                    node->parent->parent->color = RED;
                    rotateLeft(node->parent->parent);
                }
            }
        }
    }

    this->root->color = BLACK;
}


template<class K, class T>
void RedBlackTree<K,T>::remove(const K& key)
{
    RBTNode* z = this->find(key);
    if (!z) return;
    
    RBTNode* y = z;
    RBTNode* x;
    Color yOriginalColor = y->color;
    
    if (!z->left)
    {
        x = z->right;
        transplant(z, z->right);
    }
    else if (!z->right)
    {
        x = z->left;
        transplant(z, z->left);
    }
    else
    {
        y = maximum(z->left);
        yOriginalColor = y->color;
        x = y->left;
        
        if (y->parent == z)
        {
            if (x) x->parent = y;
        }
        else
        {
            transplant(y, y->left);
            y->left = z->left;
            y->left->parent = y;
        }
        
        transplant(z, y);
        y->right = z->right;
        y->right->parent = y;
        y->color = z->color;
    }
    
    delete z;
    
    if (yOriginalColor == BLACK)
    {
        removeFixing(x);
    }
}

template<class K, class T>
void RedBlackTree<K,T>::removeFixing(RBTNode* x)
{
    while (x != this->root && (!x || x->color == BLACK))
    {
        if (x == x->parent->left)
        {
            RBTNode* s = x->parent->right;
            
            if (s && s->color == RED)
            {
                s->color = BLACK;
                x->parent->color = RED;
                rotateLeft(x->parent);
                s = x->parent->right;
            }
            
            if (!s || ((!s->left || s->left->color == BLACK) &&
                       (!s->right || s->right->color == BLACK)))
            {
                if (s) s->color = RED;
                x = x->parent;
            }
            else
            {
                if (!s->right || s->right->color == BLACK)
                {
                    if (s->left) s->left->color = BLACK;
                    s->color = RED;
                    rotateRight(s);
                    s = x->parent->right;
                }
                
                s->color = x->parent->color;
                x->parent->color = BLACK;
                if (s->right) s->right->color = BLACK;
                rotateLeft(x->parent);
                x = this->root;
            }
        }
        else
        {
            RBTNode* s = x->parent->left;
            
            if (s && s->color == RED)
            {
                s->color = BLACK;
                x->parent->color = RED;
                rotateRight(x->parent);
                s = x->parent->left;
            }
            
            if (!s || ((!s->left || s->left->color == BLACK) &&
                       (!s->right || s->right->color == BLACK)))
            {
                if (s) s->color = RED;
                x = x->parent;
            }
            else
            {
                if (!s->left || s->left->color == BLACK)
                {
                    if (s->right) s->right->color = BLACK;
                    s->color = RED;
                    rotateLeft(s);
                    s = x->parent->left;
                }
                
                s->color = x->parent->color;
                x->parent->color = BLACK;
                if (s->left) s->left->color = BLACK;
                rotateRight(x->parent);
                x = this->root;
            }
        }
    }
    if (x) x->color = BLACK;
}


template<class K, class T>
typename RedBlackTree<K,T>::RBTNode* RedBlackTree<K,T>::maximum(RBTNode* node)
{
    while (node->right)
        node = node->right;
    return node;
}


template<class K, class T>
void RedBlackTree<K,T>::transplant(RBTNode* u, RBTNode* v)
{
    if (!u->parent)
    {
        this->root = v;
    }
    else if (u == u->parent->left)
    {
        u->parent->left = v;
    }
    else
    {
        u->parent->right = v;
    }
    
    if (v)
    {
        v->parent = u->parent;
    }
}

// =====================================
// VectorRecord implementation
// =====================================

// Overload operator << for VectorRecord - prints only the id
std::ostream& operator<<(std::ostream& os, const VectorRecord& record) {
    os << record.id;
    return os;
}

// =====================================
// VectorStore implementation
// =====================================
void VectorStore::rebuildTreeWithNewRoot(VectorRecord* newRoot)
{
    if(!newRoot) return;
    
    // Lấy tất cả vector
    vector<VectorRecord*> records = getAllVectorsSortedByDistance();

    // Xóa cây cũ
    delete vectorStore;
    vectorStore = new AVLTree<double, VectorRecord>();

    // Chèn lại vào cây mới
    for(VectorRecord* rec : records)
        vectorStore->insert(rec->distanceFromReference, *rec);
    
    rootVector = newRoot;
}




VectorStore::VectorStore(int dimension, vector<float> *(*embeddingFunction)(const string &), const vector<float> &referenceVector)
{
    this->dimension = dimension;
    this->embeddingFunction = embeddingFunction;
    this->referenceVector = new vector<float>(referenceVector);
    vectorStore = new AVLTree<double, VectorRecord>();
    normIndex = new RedBlackTree<double, VectorRecord>();
    rootVector = nullptr;
    count = 0;
    averageDistance = 0.0;
}


// VectorStore::~VectorStore()
// {
//     this->clear();
// }


VectorStore::~VectorStore() {
    delete referenceVector;
    referenceVector = nullptr;

    delete vectorStore;
    vectorStore = nullptr;

    delete normIndex;
    normIndex = nullptr;

    this->count = 0;
    this->averageDistance = 0.0;
    this->dimension = 0;
}


int VectorStore::size()
{
    return this->count;
}


bool VectorStore::empty()
{
    return this->size() == 0;
}


void VectorStore::clear()
{
    vectorStore->clear();
    normIndex->clear();
    if(rootVector) delete rootVector;

    rootVector = nullptr;
    this->count = 0;
    this->averageDistance = 0.0;
}


vector<float> *VectorStore::preprocessing(string rawText)
{
    vector<float> *vec = embeddingFunction(rawText);

    if(!vec) return nullptr;

    if((int)vec->size() > this->dimension)
    {
        vec->resize(this->dimension);
    }

    else if((int)vec->size() < this->dimension)
    {
        vec->resize(this->dimension, 0.0f);
    }

    return vec;
}


// void VectorStore::addText(string rawText)
// {
//     vector<float> *temp = preprocessing(rawText);
//     if(!temp || !referenceVector || temp->empty()) return;

//     double dist = distanceByMetric(*referenceVector, *temp, "euclidean");

//     double total = averageDistance * count;
//     total += dist;
//     count++;
//     averageDistance = total / count;

//     double norm = 0.0;
//     for(auto val : *temp)
//         norm += val * val;
//     norm = sqrt(norm);

//     VectorRecord* temprecord = new VectorRecord(count, rawText, temp, dist);

//     if(!rootVector)
//     {
//         rootVector = temprecord;
//         vectorStore->insert(dist, *temprecord);
//         normIndex->insert(norm, *temprecord);
//         return;
//     }

//     vectorStore->insert(dist, *temprecord);
//     normIndex->insert(norm, *temprecord);

//     if(fabs(dist - averageDistance) < fabs(rootVector->distanceFromReference - averageDistance))
//     {
//         rebuildTreeWithNewRoot(temprecord);
//         rootVector = temprecord;
//     }
// }


void VectorStore::addText(string rawText)
{
    // 1. Tiền xử lý -> vector<float>
    vector<float>* temp = preprocessing(rawText);
    if(!temp || temp->empty() || !referenceVector) return;

    // 2. Tính khoảng cách Euclidean từ reference (1 lần duy nhất O(d))
    double dist = distanceByMetric(*referenceVector, *temp, "euclidean");

    // 3. Cập nhật averageDistance
    double total = averageDistance * count;
    total += dist;
    count++;
    averageDistance = total / count;

    // 4. Tính chuẩn Euclidean của vector (norm)
    double norm = 0.0;
    for(float x : *temp) norm += x * x;
    norm = sqrt(norm);

    // 5. Tạo bản ghi mới
    VectorRecord* rec = new VectorRecord(count, rawText, temp, dist);

    // 6. Nếu store rỗng -> vector đầu tiên = root
    if(!rootVector)
    {
        rootVector = rec;
        vectorStore->insert(dist, *rec);
        normIndex->insert(norm, *rec);
        return;
    }

    // 7. Chèn vào hai cây
    vectorStore->insert(dist, *rec);
    normIndex->insert(norm, *rec);

    // 8. Kiểm tra root mới: nếu rec gần averageDistance hơn root hiện tại
    double currentDiff = fabs(rootVector->distanceFromReference - averageDistance);
    double newDiff     = fabs(dist - averageDistance);

    if(newDiff < currentDiff)
    {
        rebuildTreeWithNewRoot(rec);
        rootVector = rec;
    }
}


VectorRecord* VectorStore::getVector(int index)
{
    if(index < 0 || index >= count || !vectorStore)
        throw std::out_of_range("Index is invalid!");

    vector<VectorRecord*> inorderList;

    collectInorderHelper(vectorStore->getRoot(), inorderList);

    return inorderList[index];
}


void VectorStore::collectInorderHelper(AVLTree<double, VectorRecord>::AVLNode* node,
                                 std::vector<VectorRecord*>& out)
{
    if(!node) return;
    collectInorderHelper(node->pLeft, out);
    out.push_back(&(node->data));
    collectInorderHelper(node->pRight, out);
}


string VectorStore::getRawText(int index)
{
    VectorRecord *temprec = getVector(index);

    if(!temprec || index < 0 || index > count - 1) throw out_of_range("Index is invalid!");
    return temprec->rawText;
}


int VectorStore::getId(int index)
{
    VectorRecord *temprec = getVector(index);

    if(!temprec || index < 0 || index > count - 1) throw out_of_range("Index is invalid!");

    return temprec->id;
}


bool VectorStore::removeAt(int index)
{
    VectorRecord *target = getVector(index);

    if(index < 0 || index > count - 1) throw out_of_range("Index is invalid!");

    if(!target) return false;

    double total = averageDistance * count;
    total -= target->distanceFromReference;
    count--;

    if(vectorStore)
    {
        vectorStore->remove(target->distanceFromReference);
    }

    double norm = 0.0;
    for(auto v : *target->vector)
    {
        norm += v * v;
    }

    norm = sqrt(norm);

    if(normIndex) normIndex->remove(norm);

    if(rootVector == target)
    {
        if(count > 0)
        {
            VectorRecord *newRoot = findVectorNearestToDistance(averageDistance);
            if(newRoot)
            {
                rebuildTreeWithNewRoot(newRoot);
                rootVector = newRoot;
            }
        }
        else
        {
            rootVector = nullptr;
        }
    }

    if(target->vector) delete target->vector;
    delete target;

    return true;
}


static void buildBalancedHelper(
    AVLTree<double, VectorRecord>* tree,
    std::vector<VectorRecord*>& arr,
    int l,
    int r)
{
    if(l > r) return;

    int mid = (l + r) / 2;

    VectorRecord* rec = arr[mid];
    tree->insert(rec->distanceFromReference, *rec);

    buildBalancedHelper(tree, arr, l, mid - 1);
    buildBalancedHelper(tree, arr, mid + 1, r);
}


void VectorStore::setReferenceVector(const vector<float> &newReference)
{
    if(newReference.size() != dimension) return;
    *referenceVector = newReference;

    vector<VectorRecord*> temprecords = getAllVectorsSortedByDistance();

    if(temprecords.empty())
    {
        rootVector = nullptr;
        averageDistance = 0.0;
        return;
    }

    double sum = 0.0;

    for(VectorRecord* rec : temprecords)
    {
        rec->distanceFromReference =
            distanceByMetric(*referenceVector, *(rec->vector), "euclidean");

        sum += rec->distanceFromReference;
    }

    averageDistance = sum / temprecords.size();

    VectorRecord *newRoot = nullptr;
    double temp = 1000000000;

    for(VectorRecord *rec : temprecords)
    {
        double diff = fabs(rec->distanceFromReference - averageDistance);
        if(diff < temp)
        {
            temp = diff;
            newRoot = rec;
        }
    }

    rootVector = newRoot;

    // bubble-sort
    for (int i = 0; i < (int)temprecords.size() - 1; i++)
    {
        for (int j = 0; j < (int)temprecords.size() - i - 1; j++)
        {
            if (temprecords[j]->distanceFromReference >
                temprecords[j + 1]->distanceFromReference)
            {
                VectorRecord* tmp = temprecords[j];
                temprecords[j] = temprecords[j + 1];
                temprecords[j + 1] = tmp;
            }
        }
    }

    delete vectorStore;
    vectorStore = new AVLTree<double, VectorRecord>();

    // Gọi helper không dùng lambda
    buildBalancedHelper(vectorStore, temprecords, 0, (int)temprecords.size() - 1);
}


vector<float> *VectorStore::getReferenceVector() const
{
    return referenceVector;
}


VectorRecord *VectorStore::getRootVector() const
{
    return rootVector;
}


double VectorStore::getAverageDistance() const
{
    return averageDistance;
}


void VectorStore::setEmbeddingFunction(vector<float> *(*newEmbeddingFunction)(const string &))
{
    this->embeddingFunction = newEmbeddingFunction;
}


void (*VectorStore::pendingAction)(vector<float>&, int, string&) = nullptr;


void VectorStore::callAction(const VectorRecord &rec)
{
    // Gọi action với đúng tham số
    pendingAction(*(rec.vector), rec.id,
                  const_cast<string&>(rec.rawText));
}


void VectorStore::forEach(void (*action)(vector<float>&, int, string&))
{
    if(!vectorStore || !vectorStore->root) return;

    pendingAction = action;
    vectorStore->inorderTraversal(callAction);
    pendingAction = nullptr;
}


vector<int> VectorStore::getAllIdsSortedByDistance() const
{
    vector<const VectorRecord*> result;
    vectorStore->inorderCollect(result);

    vector<int> id;

    for(auto rec : result)
    {
        if(!rec) continue;
        id.push_back(rec->id);
    }

    return id;
}


vector<VectorRecord *> VectorStore::getAllVectorsSortedByDistance() const
{
    vector<const VectorRecord*> result;
    vectorStore->inorderCollect(result);

    vector<VectorRecord*> records;

    for(auto rec : result)
    {
        records.push_back(const_cast<VectorRecord*>(rec));
    }

    return records;
}


double VectorStore::cosineSimilarity(const vector<float> &v1, const vector<float> &v2)
{
    if(v1.size() != v2.size() || v1.empty()) return 0.0;

    double dot = 0.0;
    double normA = 0.0;
    double normB = 0.0;

    for(size_t i=0; i < v1.size(); i++)
    {
        dot += v1[i] * v2[i];
        normA += pow(v1[i],2);
        normB += pow(v2[i], 2);
    }

    if(normA == 0.0 || normB == 0.0) return 0.0;

    return dot / (sqrt(normA) * sqrt(normB));
}


double VectorStore::l1Distance(const vector<float> &v1, const vector<float> &v2)
{
    if(v1.size() != v2.size() || v1.empty()) return 0.0;

    double result = 0.0;

    for(size_t i=0; i < v1.size(); i++)
    {
        result += fabs(v1[i] - v2[i]);
    }

    return result;
}


double VectorStore::l2Distance(const vector<float> &v1, const vector<float> &v2)
{
    if(v1.size() != v2.size() || v1.empty()) return 0.0;

    double result = 0.0;

    for(size_t i=0; i < v1.size(); i++)
    {
        result += pow(v1[i] - v2[i], 2);
    }

    return sqrt(result);
}


double VectorStore::cosineSimilarity(const vector<float> &v1, const vector<float> &v2) const
{
    if(v1.size() != v2.size() || v1.empty()) return 0.0;

    double dot = 0.0;
    double normA = 0.0;
    double normB = 0.0;

    for(size_t i=0; i < v1.size(); i++)
    {
        dot += v1[i] * v2[i];
        normA += pow(v1[i],2);
        normB += pow(v2[i], 2);
    }

    if(normA == 0.0 || normB == 0.0) return 0.0;

    return dot / (sqrt(normA) * sqrt(normB));
}


double VectorStore::l1Distance(const vector<float> &v1, const vector<float> &v2) const
{
    if(v1.size() != v2.size() || v1.empty()) return 0.0;

    double result = 0.0;

    for(size_t i=0; i < v1.size(); i++)
    {
        result += fabs(v1[i] - v2[i]);
    }

    return result;
}


double VectorStore::l2Distance(const vector<float> &v1, const vector<float> &v2) const
{
    if(v1.size() != v2.size() || v1.empty()) return 0.0;

    double result = 0.0;

    for(size_t i=0; i < v1.size(); i++)
    {
        result += pow(v1[i] - v2[i], 2);
    }

    return sqrt(result);
}


double VectorStore::estimateD_Linear(const vector<float> &query, int k, double averageDistance, const vector<float> &reference, double c0_bias, double c1_slope)
{
    auto d_r = l2Distance(query, reference);

    return fabs(d_r - averageDistance) + c1_slope * averageDistance * k + c0_bias;
}


int VectorStore::findNearest(const vector<float> &query, string metric)
{
    if (!vectorStore || !vectorStore->getRoot())
        return -1;

    struct Ctx {
        const vector<float>* query;
        string metric;
        double bestdist;
        int bestId;
        const VectorStore* store;
    };

    Ctx ctx { &query, metric, 1e9, -1, this };

    auto callback = [](const VectorRecord &rec, void* ptr)
    {
        Ctx* c = (Ctx*)ptr;
        double dist = 0.0;

        if (c->metric == "cosine")
            dist = 1.0 - c->store->cosineSimilarity(*rec.vector, *c->query);

        else if (c->metric == "euclidean")
            dist = c->store->l2Distance(*rec.vector, *c->query);

        else if (c->metric == "manhattan") 
            dist = c->store->l1Distance(*rec.vector, *c->query);

        else 
            throw invalid_metric();

        if (dist < c->bestdist) {
            c->bestdist = dist;
            c->bestId = rec.id;
        }
    };

    vectorStore->inorderTraversal(callback, &ctx);

    return ctx.bestId;
}


static void collectNodes_Range(
    typename RedBlackTree<double, VectorRecord>::RBTNode* node,
    double low, double high,
    std::vector<VectorRecord*>& out)
{
    if(!node) return;

    if(node->key >= low)
        collectNodes_Range(node->left, low, high, out);

    if(node->key >= low && node->key <= high)
        out.push_back(&node->data);

    if(node->key <= high)
        collectNodes_Range(node->right, low, high, out);
}


int* VectorStore::topKNearest(const vector<float>& query, int k, string metric)
{
    if (k <= 0 || k > count)
        throw invalid_k_value();

    // 1. Euclidean norm of query
    double n_q = 0;
    for (float v : query) n_q += v * v;
    n_q = sqrt(n_q);

    // 2. Estimate radius based on metric
    double D = estimateD_Linear(query, k, averageDistance, *referenceVector);

    // 2.5 filter by min/max ONLY FOR EUCLIDEAN
    if (metric == "euclidean") {
        if (getMinDistance() > n_q + D || getMaxDistance() < n_q - D) {
            int* emptyResult = new int[0];
            return emptyResult;
        }
    }

    // 3. Collect candidates in [n_q - D, n_q + D]
    vector<VectorRecord*> candidates;
    collectNodes_Range(normIndex->getRoot(), n_q - D, n_q + D, candidates);
    cout << "Value m: " << candidates.size() << endl;
    // 4. Compute exact dist + keep top-k
    auto cmp = [](const auto& a, const auto& b){
        return a.first > b.first; // min-heap comparator
    };
    priority_queue<pair<double,int>, vector<pair<double,int>>, decltype(cmp)> pq(cmp);

    for (auto rec : candidates)
    {
        double dist;
        if (metric == "cosine")
            dist = 1.0 - cosineSimilarity(*rec->vector, query);
        else if (metric == "euclidean")
            dist = l2Distance(*rec->vector, query);
        else if (metric == "manhattan")
            dist = l1Distance(*rec->vector, query);
        else
            throw invalid_metric();

        pq.push({dist, rec->id});
        if ((int)pq.size() > k)
            pq.pop();
    }

    // 5. Extract result
    int sz = pq.size();
    int* result = new int[sz];
    for (int i = sz - 1; i >= 0; i--) {
        result[i] = pq.top().second;
        pq.pop();
    }

    return result;
}

// *VectorStore::topKNearest(const std::vector<float> &query, int k, std::string metric){
//     if(k <= 0 || k > count) { 
//         throw invalid_argument("invalid_k_value");
//     }
//     double n_q = euclidNorm(query);
//     double D = estimateD_Linear(query, k, this->averageDistance, *(this->referenceVector), 1e-9, 0.05);
//     auto low = normIndex->lowerBoundNode(std::max(0.0, n_q - D));
//     auto up = normIndex->upperBoundNode(n_q + D);
//     auto current = low;
//     auto end = up;
//     int m = 0;
//     vector<VectorRecord*> candidates;
//     while (current != end && current != nullptr) {
//         m++;
//         candidates.push_back(&(current->data)); 
//         current = normIndex->nextNode(current); 
//     }
//     cout << "Value m: " << m << '\n';
//     vector<pair<double, int>> rankedCandidates;
//     int mode = 0; 
//     for(int i = 0; i < candidates.size(); i++){
//         double val = 0.0;
//         if(metric == "cosine"){
//             val = cosineSimilarity(query, *candidates[i]->vector);
//             mode = 1; 
//         }
//         else if(metric == "euclidean"){
//             val = l2Distance(query, *candidates[i]->vector);
//             mode = 0; 
//         }
//         else if(metric == "manhattan"){
//             val = l1Distance(query, *candidates[i]->vector);
//             mode = 0; 
//         }
//         else{
//             throw std::invalid_argument("invalid_metric");
//         }
//         rankedCandidates.push_back({val, candidates[i]->id});
//     }
//     if (!rankedCandidates.empty()) {
//         sort_Pair(rankedCandidates, mode, 0, rankedCandidates.size() - 1);
//     }
//     int finalK = (k < m) ? k : m;
//     int *res = new int[finalK];
//     for(int i = 0; i < finalK; i++){
//         res[i] = rankedCandidates[i].second;
//     }
//     return res;
// }

int* VectorStore::rangeQueryFromRoot(double minDist, double maxDist) const
{
    if(!vectorStore || !vectorStore->root) return nullptr;

    vector<int> result;
    collectInRange(vectorStore->getRoot(), minDist, maxDist, result);

    if(result.empty()) return nullptr;

    int *arr = new int[result.size()];
    for(size_t i = 0; i < result.size(); i++) arr[i] = result[i];

    return arr;
}


void VectorStore::collectInRange(
    typename AVLTree<double, VectorRecord>::AVLNode* node,
    double minDist,
    double maxDist,
    std::vector<int>& result
) const
{
    if(!node) return;

    if(node->data.distanceFromReference > minDist)
        collectInRange(node->pLeft, minDist, maxDist, result);

    if(node->data.distanceFromReference >= minDist &&
       node->data.distanceFromReference <= maxDist)
        result.push_back(node->data.id);

    if(node->data.distanceFromReference < maxDist)
        collectInRange(node->pRight, minDist, maxDist, result);
}


int *VectorStore::rangeQuery(const vector<float> &query, double radius, string metric) const
{
    if(metric != "cosine" && metric != "euclidean")
        throw invalid_metric();

    if(!rootVector) return nullptr;

    int *result = new int[count];
    int found = 0;

    struct RangeQueryContext {
        const vector<float>* query;
        double radius;
        string metric;
        int* result;
        int* found;
        const VectorStore* store;
    };

    RangeQueryContext rqctx { &query, radius, metric, result, &found, this };

    auto callback = [](const VectorRecord& rec, void* ctx) {
        auto* c = (RangeQueryContext*)ctx;
        double dist = c->store->distanceByMetric(
            *(c->query), *(rec.vector), c->metric
        );

        if(dist <= c->radius)
            c->result[ (*(c->found))++ ] = rec.id;
    };

    vectorStore->inorderTraversal(callback, &rqctx);

    return result;
}


// Helper tĩnh hoặc thành viên
static void boundingBoxHelper(
    AVLTree<double, VectorRecord>::AVLNode* node,
    const std::vector<float>& minBound,
    const std::vector<float>& maxBound,
    std::vector<int>& result
) {
    if(!node) return;

    // Duyệt cây con trái
    boundingBoxHelper(node->pLeft, minBound, maxBound, result);

    // Kiểm tra node hiện tại
    const std::vector<float>& v = *(node->data.vector);
    if(v.size() == minBound.size()) {
        bool inside = true;
        for(size_t i=0; i<v.size(); i++) {
            if(v[i] < minBound[i] || v[i] > maxBound[i]) {
                inside = false;
                break;
            }
        }
        if(inside) result.push_back(node->data.id);
    }

    // Duyệt cây con phải
    boundingBoxHelper(node->pRight, minBound, maxBound, result);
}

// Hàm boundingBoxQuery chính
int* VectorStore::boundingBoxQuery(const std::vector<float>& minBound, const std::vector<float>& maxBound) const {
    if(!vectorStore || !vectorStore->root) return nullptr;
    if(minBound.size() != maxBound.size()) return nullptr;

    std::vector<int> result;
    boundingBoxHelper(vectorStore->getRoot(), minBound, maxBound, result);

    if(result.empty()) return nullptr;

    int* ans = new int[result.size()];
    for(size_t i=0; i<result.size(); i++) ans[i] = result[i];
    return ans;
}


// helper tĩnh hoặc thành viên
static void getMaxHelper(AVLTree<double, VectorRecord>::AVLNode* node, double &maxDist) {
    if(!node) return;
    getMaxHelper(node->pLeft, maxDist);
    if(node->data.distanceFromReference > maxDist)
        maxDist = node->data.distanceFromReference;
    getMaxHelper(node->pRight, maxDist);
}

double VectorStore::getMaxDistance() const {
    if(!vectorStore || !vectorStore->root) return 0.0;
    double maxDist = -1.0;
    getMaxHelper(vectorStore->getRoot(), maxDist);
    return maxDist;
}


double VectorStore::getMinDistance() const
{
    if(!vectorStore || !vectorStore->root) return 0.0;

    auto node = vectorStore->root;
    while(node->pLeft) node = node->pLeft;
    
    return node->data.distanceFromReference;
}


VectorRecord VectorStore::computeCentroid(const vector<VectorRecord*> &records) const
{
    int d = (int)records[0]->vector->size();
    int m = (int)records.size();

    vector<float> *centeroid = new vector<float>(d, 0.0f);

    for(auto &rec : records)
    {
        for(int i=0; i < d; i++)
        {
            (*centeroid)[i] += (*rec->vector)[i];
        }
    }

    for(int i=0; i < d; i++)
    {
        (*centeroid)[i] /= m;
    }

    VectorRecord result(-1, "centroid", centeroid, 0.0);

    return result;
}


VectorRecord* VectorStore::findVectorNearestToDistance(double targetDistance) const
{
    if (!vectorStore || !vectorStore->getRoot())
        return nullptr;

    struct Ctx {
        double target;
        double mindiff;
        VectorRecord* nearest;
    };

    Ctx ctx { targetDistance, 1e12, nullptr };

    auto callback = [](const VectorRecord& rec, void* ptr)
    {
        Ctx* c = (Ctx*)ptr;

        double diff = fabs(rec.distanceFromReference - c->target);

        if (diff < c->mindiff) {
            c->mindiff = diff;
            c->nearest = (VectorRecord*)&rec;
        }
    };

    vectorStore->inorderTraversal(callback, &ctx);

    return ctx.nearest;
}


double VectorStore::distanceByMetric(const vector<float> &a, const vector<float> &b, const string &metric) const
{
    if(metric == "cosine") return 1.0 - cosineSimilarity(a,b);

    else if(metric == "euclidean") return l2Distance(a,b);

    else if(metric == "manhattan") return l1Distance(a,b);

    else throw invalid_metric();
}
//TODO: Implement all VectorStore methods here

// Explicit template instantiation for the type used by VectorStore
template class AVLTree<double, VectorRecord>;
template class AVLTree<double, double>;
template class AVLTree<int, double>;
template class AVLTree<int, int>;
template class AVLTree<double, string>;
template class AVLTree<int, string>;

template class RedBlackTree<double, VectorRecord>;
template class RedBlackTree<double, double>;
template class RedBlackTree<int, double>;
template class RedBlackTree<int, int>;
template class RedBlackTree<double, string>;
template class RedBlackTree<int, string>;



