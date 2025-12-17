
//  List class  header
//  Doubly Linked List

#include <assert.h>
#include <stdio.h>
#include <functional>

#define maxFanout 10000

template <class DType> // DType must have assign =
class List
{
public:
    List();       // empty list;
    List(List &); // copy constructor
    void kill();  // like destructor
    ~List();
    int Size();
    bool Empty();
    void SetToHead();
    void SetToTail();
    bool SetToLoc(unsigned int); // true if succesful
    bool AtHead();
    bool AtTail();
    unsigned int Where();   // loc, latest loc
    bool Fore();            // move foreward
    bool Back();            // move backward
    void Insert(DType &);   // after curr++
    DType *Access();        // curr
    void EnQueue(DType &);  // at head
    void DeQueue();         // remove at tail;
    bool Remove();          // curr--; false if list empty
    void operator=(List &); // assignment operator
    void Traverse(void (*)(DType *));
    void RTraverse(void (*)(DType *));
    bool IsIn(DType &);
    void Insert_pri(DType &item);
    void InsertWithWFQ(DType &jb);
    void sort();
    DType RemoveBestTask();
    double calculateWeight(DType &task);
    void circleList();
    // 分割链表为两部分
    List<DType> split()
    {
        List<DType> second;
        if (head == nullptr || head->Nxt == nullptr)
            return second;

        LNode *slow = head;
        LNode *fast = head->Nxt;
        while (fast != nullptr)
        {
            fast = fast->Nxt;
            if (fast != nullptr)
            {
                slow = slow->Nxt;
                fast = fast->Nxt;
            }
        }
        second.head = slow->Nxt;
        second.head->Prev = nullptr;
        slow->Nxt = nullptr;
        second.tail = tail;
        tail = slow;
        updateSize();
        second.updateSize();
        return second;
    }

    // 更新链表长度
    void updateSize()
    {
        size_t count = 0;
        LNode *node = head;
        while (node != nullptr)
        {
            ++count;
            node = node->Nxt;
        }
        sz = count;
    }

    /*   int  MIsIn(DType &X) {int keep,val=0;
                              if(Empty()) return 0;
                               keep = loc;
                               SetToHead();
                       do if(*Access()==X) {val=loc; break;} while(Fore());
                       SetToHead(); cout << loc<<" "<<keep<<endl;
                     for(; loc<keep;) Fore(); return val; }
    */
protected:
    struct LNode
    {
        DType Data;
        LNode *Nxt, *Prev;
    };
    LNode *head, *tail, *curr;
    unsigned int loc, tl, sz; // for user classes  sz:size
};

// template <class DType>
// void List<DType>::Insert_pri(DType &item)
// {
//     LNode *newNode = new LNode;
//     assert(newNode != NULL);
//     newNode->Data = item;
//     newNode->Nxt = NULL;
//     newNode->Prev = NULL;

//     if (head == NULL)
//     { // 如果列表为空，初始化头和尾
//         head = tail = curr = newNode;
//         loc = tl = sz = 1;
//     }
//     else
//     {
//         LNode *temp = head;
//         // 寻找合适的插入位置，保持执行时间升序
//         while (temp != NULL && temp->Data.etim < item.etim)
//         {
//             temp = temp->Nxt;
//         }
//         // 找遍整张表都没合适的位置，则插入到表尾
//         if (temp == NULL)
//         { // 插入到列表尾部
//             tail->Nxt = newNode;
//             newNode->Prev = tail;
//             tail = newNode;
//         }
//         else
//         { // 插入到列表中间或头部
//             newNode->Nxt = temp;
//             newNode->Prev = temp->Prev;
//             if (temp->Prev)
//             {
//                 temp->Prev->Nxt = newNode;
//             }
//             else
//             {
//                 head = newNode;
//             }
//             temp->Prev = newNode;
//             loc++;
//             tl++;
//             sz++;
//         }
//     }
//     // updateSize();  // 更新链表大小
// }

template <class DType>
void List<DType>::Insert_pri(DType &jb)
{
  // 创建新节点
    LNode *newNode = new LNode;
    assert(newNode != NULL);
    newNode->Data = jb;
    newNode->Nxt = NULL;
    newNode->Prev = NULL;

    // 如果队列为空，直接作为头节点
    if (head == NULL) { 
        head = tail = curr = newNode; // 头、尾、当前指针都指向新节点
        loc = tl = sz = 1; // 初始化位置、尾部索引、大小
        return;
    }

    LNode *temp = head;
    unsigned int newLoc = 1; // 记录新节点的插入位置

    // 遍历链表，找到合适的插入位置（按执行时间升序）
    while (temp != NULL && temp->Data.etim < jb.etim) {
        temp = temp->Nxt;
        newLoc++;
    }

    if (temp == NULL) { 
        // 遍历到链表末尾，插入到尾部
        tail->Nxt = newNode;
        newNode->Prev = tail;
        tail = newNode;
        // loc = ++tl; // 位置更新为尾部
    } else { 
        // 在链表中间插入
        newNode->Nxt = temp;
        newNode->Prev = temp->Prev;
        if (temp->Prev) {
            temp->Prev->Nxt = newNode;
        } else {
            head = newNode; // 说明插入到了头部
        }
        temp->Prev = newNode;
        loc = newLoc; // 记录插入位置
    }
    
    curr = newNode; // 确保 curr 指向新插入的节点
    tl++; // 更新尾部位置
    sz++; // 更新链表大小
}


template <class DType>
// 计算任务的权重
double List<DType>::calculateWeight(DType &task) {
    return (1 / task.etim) * 0.3 + (task.nowtime - task.stime) * 0.7; // 执行时间占比30%权重 等待时间占比70%权重
}

// template <class DType>
// void List<DType>::InsertWithWFQ(DType &jb) { // 本函数巨大缺陷，无法控制curr指针和loc指针，正常来说，每次插入之后这两个指针必然指向新元素
//     // 计算任务权重
//     double weight = calculateWeight(jb);

//     LNode *newNode = new LNode;
//     assert(newNode != NULL);
//     newNode->Data = jb;
//     newNode->Nxt = NULL;
//     newNode->Prev = NULL;

//     if (head == NULL)
//     { // 如果队列为空，初始化头和尾
//         head = tail = curr = newNode;
//         loc = tl = sz = 1;
//     }
//     else
//     {
//         LNode *temp = head;
//         // 寻找合适的插入位置，保持权重降序（最大权重优先）
//         while (temp != NULL && (calculateWeight(temp->Data)) > weight)
//         {
//             temp = temp->Nxt;
//         }

//         // 如果遍历完所有任务，没有找到合适的位置，直接插入到队尾
//         if (temp == NULL)
//         { // 插入到列表尾部
//             tail->Nxt = newNode;
//             newNode->Prev = tail;
//             tail = newNode;
//         }
//         else
//         { // 插入到列表中间或头部
//             newNode->Nxt = temp;
//             newNode->Prev = temp->Prev;
//             if (temp->Prev)
//             {
//                 temp->Prev->Nxt = newNode;
//             }
//             else
//             {
//                 head = newNode;
//             }
//             temp->Prev = newNode;
//             loc++;
//             tl++;
//             sz++;
//         }
//     }
// }


template <class DType>
void List<DType>::InsertWithWFQ(DType &jb) {
    // 计算任务权重
    double weight = calculateWeight(jb);

    // 创建新节点
    LNode *newNode = new LNode;
    assert(newNode != NULL);
    newNode->Data = jb;
    newNode->Nxt = NULL;
    newNode->Prev = NULL;

    // 如果队列为空，直接作为头节点
    if (head == NULL) { 
        head = tail = curr = newNode; // 头、尾、当前指针都指向新节点
        loc = tl = sz = 1; // 初始化位置、尾部索引、大小
        return;
    }

    LNode *temp = head;
    unsigned int newLoc = 1; // 记录新节点的插入位置

    // 遍历链表，找到合适的插入位置（按权重降序）
    while (temp != NULL && calculateWeight(temp->Data) > weight) {
        temp = temp->Nxt;
        newLoc++;
    }

    if (temp == NULL) { 
        // 遍历到链表末尾，插入到尾部
        tail->Nxt = newNode;
        newNode->Prev = tail;
        tail = newNode;
        // loc = ++tl; // 位置更新为尾部
    } else { 
        // 在链表中间插入
        newNode->Nxt = temp;
        newNode->Prev = temp->Prev;
        if (temp->Prev) {
            temp->Prev->Nxt = newNode;
        } else {
            head = newNode; // 说明插入到了头部
        }
        temp->Prev = newNode;
        loc = newLoc; // 记录插入位置
    }
    
    curr = newNode; // 确保 curr 指向新插入的节点
    tl++; // 更新尾部位置
    sz++; // 更新链表大小
}

// template <class DType>
// DType List<DType>::RemoveBestTask() {
//     if (head == NULL)
//         throw std::runtime_error("List is empty, no task to remove");

//     curr = head;
//     unsigned loc_cur = 1, best_loc = 1;
//     LNode *bestNode = head;
//     double bestWeight = calculateWeight(bestNode->Data); // 假设 calculateWeight 是计算权重的函数

//     // 遍历链表，找到最适合的任务节点（即权重最小的节点）
//     while (curr != NULL) {
//         double tempWeight = calculateWeight(curr->Data);
//         if (tempWeight > bestWeight) {
//             bestNode = curr;
//             best_loc = loc_cur;
//             bestWeight = tempWeight;
//         }
//         curr = curr->Nxt;
//         loc_cur ++;
//     }

//     // 移动到最佳节点的位置
//     SetToLoc(best_loc);
//     // 使用 Remove() 函数删除找到的任务
//     DType bestTask = bestNode->Data;

//     // 调用 Remove 函数删除当前节点
//     if (bestNode != NULL) {
//         Remove(); // 调用已经实现的 Remove 函数删除当前节点
//     }

//     return bestTask; // 返回被删除的任务
// }

template <class DType>
DType List<DType>::RemoveBestTask() {
    if (head == NULL)
        throw std::runtime_error("List is empty, no task to remove");

    LNode *temp = head;
    LNode *bestNode = head;
    unsigned bestLoc = 1;  // 记录最佳任务的位置
    unsigned currentLoc = 1;  // 遍历时的当前位置
    double bestWeight = calculateWeight(bestNode->Data);

    // 遍历链表，找到权重最高的任务（WFQ调度策略）
    while (temp != NULL) {
        double tempWeight = calculateWeight(temp->Data);
        if (tempWeight > bestWeight) {
            bestNode = temp;
            bestLoc = currentLoc; // 记录最优任务的位置
            bestWeight = tempWeight;
        }
        temp = temp->Nxt;
        currentLoc++;
    }

    // 记录最优任务信息
    DType bestTask = bestNode->Data;

    // 移动 `curr` 到最优任务所在位置
    SetToLoc(bestLoc);
    loc = bestLoc;
    
    // 调用 `Remove` 删除最优任务
    Remove();

    return bestTask;
}

template <class DType>
void List<DType>::circleList(){
  SetToHead();
  while (Fore())
  {
    /* code */
  }
  
}