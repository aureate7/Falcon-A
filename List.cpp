// List类的实现
// 双向链表
// encoding = utf-8
#include "List.h"

// 构造函数，初始化一个空链表
template <class DType>
List<DType>::List()
{
  head = tail = curr = NULL; // 初始化头指针、尾指针和当前指针为NULL
  loc = tl = sz = 0; // 初始化位置、尾部位置和大小为0
} // 空链表;

// 复制构造函数
template <class DType>
List<DType>::List(List &L)
{
  if (L.head == NULL) // 如果L是空链表
  {
    head = tail = curr = NULL; // 初始化为一个空链表
    loc = tl = sz = 0; // 位置、尾部位置和大小都设置为0
  } 
  else // 如果L不是空链表
  {
    LNode *p = L.head, *q, *r; // 使用指针p遍历L的节点，q和r用于辅助复制节点
    r = new LNode; // 创建新节点
    assert(r != NULL); // 确保节点创建成功
    r->Data = p->Data; // 复制数据
    r->Prev = NULL; // 设置前指针为NULL
    head = r; // 设置头指针为新创建的节点
    // 遍历L的每个节点进行复制
    for (tl = 1, p = p->Nxt, q = r; p != NULL; p = p->Nxt, q = r, tl++)
    {
      r = new LNode;
      assert(r != NULL);
      r->Data = p->Data;
      r->Prev = q;
      q->Nxt = r;
    }
    tail = r; // 设置尾指针为最后一个节点
    r->Nxt = NULL; // 设置尾节点的后指针为NULL
    loc = L.loc; // 复制位置信息
    SetToLoc(loc); // 设置当前位置
    sz = L.sz; // 复制大小信息
  }
}

// 清除链表，释放所有节点
template <class DType>
void List<DType>::kill()
{
  // std::cout << "[kill()] Called on List at: " << this << std::endl;
  LNode *p, *q;
  for (p = head; p != NULL; p = q) // 遍历链表
  {
    q = p->Nxt; // 保存下一个节点的地址
    delete p; // 删除当前节点
  } // 删除从头节点开始的所有节点
  head = tail = curr = NULL; // 重置头、尾、当前指针为NULL
  loc = tl = sz = 0; // 重置位置、尾部位置和大小为0
}

// 析构函数，调用kill函数释放资源
template <class DType>
List<DType>::~List() { 
  // std::cout << "[~List()] Destructing List at address: " << this << std::endl;
  kill(); 
} // 调用kill函数释放链表中的所有节点

// 判断链表是否为空
template <class DType>
bool List<DType>::Empty() { return (head == NULL); }

// 返回链表的大小
template <class DType>
int List<DType>::Size() { return sz; }

// 设置当前位置为链表头部
template <class DType>
void List<DType>::SetToHead()
{
  curr = head; // 设置当前指针为头节点
  loc = (head == NULL) ? 0 : 1; // 如果头节点为空，则位置为0，否则为1
}

// 设置当前位置为链表尾部
template <class DType>
void List<DType>::SetToTail()
{
  curr = tail; // 设置当前指针为尾节点
  loc = (head == NULL) ? 0 : tl; // 如果头节点为空，则位置为0，否则为尾部位置
}

// 根据给定的位置i设置当前位置
template <class DType>
bool List<DType>::SetToLoc(unsigned int i)
{
  if ((head == NULL) || (i > tl))
    return false; // 如果链表为空或给定位置超出范围，则返回false
  for (; loc < i; loc++)
    curr = curr->Nxt; // 向后移动当前指针直到达到指定位置
  for (; loc > i; loc--)
    curr = curr->Prev; // 向前移动当前指针直到达到指定位置
  return true; // 设置成功，返回true
}

// 判断当前位置是否在链表头部
template <class DType>
bool List<DType>::AtHead() { return ((curr == NULL) || (curr->Prev == NULL)); }

// 判断当前位置是否在链表尾部
template <class DType>
bool List<DType>::AtTail() { return ((curr == NULL) || (curr->Nxt == NULL)); }

// 返回当前位置
template <class DType>
unsigned int List<DType>::Where() { return loc; }

// 向前移动当前位置（向右边移动）
template <class DType>
bool List<DType>::Fore() // 前移（向右边移动）
{
  if ((curr == NULL) || (curr->Nxt == NULL))
    return false; // 如果当前指针为空或当前节点是尾节点，则无法前移，返回false
  curr = curr->Nxt; // 将当前指针移动到下一个节点
  loc++; // 更新位置信息
  return true; // 前移成功，返回true
}

// 向后移动当前位置（向左边移动）
template <class DType>
bool List<DType>::Back() // 后移（向左边移动）
{
  if ((curr == NULL) || (curr->Prev == NULL))
    return false; // 如果当前指针为空或当前节点是头节点，则无法后移，返回false
  curr = curr->Prev; // 将当前指针移动到上一个节点
  loc--; // 更新位置信息
  return true; // 后移成功，返回true
}

// 在当前位置插入数据 （基于cur的尾插法）
template <class DType>
void List<DType>::Insert(DType &D)
{
  LNode *p;
  p = new LNode; // 创建新节点
  assert(p != NULL); // 确保节点创建成功
  p->Data = D; // 设置节点数据
  if (head == NULL) // 如果链表为空
  {
    head = curr = tail = p; // 将新节点设置为链表的唯一节点
    loc = tl = sz = 1; // 更新位置、尾部位置和大小信息
    p->Nxt = p->Prev = NULL; // 新节点的前后指针都设置为NULL
  }
  else
  {
    p->Nxt = curr->Nxt; // 设置新节点的后指针指向当前节点的下一个节点
    p->Prev = curr; // 设置新节点的前指针指向当前节点
    if (curr->Nxt != NULL) // 如果当前节点不是尾节点
      (curr->Nxt)->Prev = p; // 设置当前节点下一个节点的前指针指向新节点
    else // 如果当前节点是尾节点
      tail = p; // 更新尾指针为新节点
    curr->Nxt = p; // 设置当前节点的后指针指向新节点
    curr = p; // 将当前指针更新为新节点
    loc++; // 更新位置信息
    tl++; // 更新尾部位置信息
    sz++; // 更新大小信息
  }
}

// 访问当前节点的数据
template <class DType>
DType *List<DType>::Access() // 访问当前节点
{
  if (curr == NULL)
    return NULL; // 如果当前指针为空，则返回NULL
  return &(curr->Data); // 返回当前节点数据的地址
}

// 将数据加入队列 （头插法）
template <class DType>
void List<DType>::EnQueue(DType &D) // 加入队列，位置和当前指针不变
{
  LNode *p;
  p = new LNode; // 创建新节点
  assert(p != NULL); // 确保节点创建成功
  p->Data = D; // 设置节点数据
  p->Nxt = head; // 将新节点的后指针设置为当前头节点
  p->Prev = NULL; // 将新节点的前指针设置为NULL
  if (head == NULL) // 如果链表为空
  {
    head = curr = tail = p; // 将新节点设置为链表的唯一节点
    loc = tl = sz = 1; // 更新位置、尾部位置和大小信息
  }
  else
  {
    head = head->Prev = p; // 将新节点设置为头节点，并更新原头节点的前指针
    loc++; // 更新位置信息
    tl++; // 更新尾部位置信息
    sz++; // 更新大小信息
  }
}

// 从队列中移除数据
template <class DType>
void List<DType>::DeQueue() // 从队列中移除，位置和当前指针改变
{
  SetToTail(); // 将当前位置设置为尾部
  Remove(); // 移除当前（尾部）节点
}

// 移除当前节点
template <class DType>
bool List<DType>::Remove() // 移除当前节点，并将当前位置向前移动
{
  if (head == NULL)
    return false; // 如果链表为空，则无法移除，返回false
  LNode *p = curr; // 保存当前节点
  if (p->Prev == NULL) // 如果当前节点是头节点
  {
    head = curr = p->Nxt; // 更新头节点为当前节点的下一个节点
    loc = (head == NULL) ? 0 : 1; // 如果头节点为空，则位置为0，否则为1
  }
  else
  {
    curr = p->Prev; // 将当前指针更新为当前节点的前一个节点
    curr->Nxt = p->Nxt; // 更新当前节点的后指针
    loc--; // 更新位置信息
  }
  if (p->Nxt == NULL) // 如果当前节点是尾节点
    tail = p->Prev; // 更新尾指针为当前节点的前一个节点
  else
    (p->Nxt)->Prev = p->Prev; // 更新当前节点下一个节点的前指针
  delete p; // 删除当前节点
  tl--; // 更新尾部位置信息
  sz--; // 更新大小信息
  return true; // 移除成功，返回true
}

// 重载赋值操作符
template <class DType>
void List<DType>::operator=(List &L)
{
  kill(); // 清除当前链表
  if (L.head == NULL)
  {
    head = tail = curr = NULL; // 如果L为空链表，则初始化为一个空链表
    loc = tl = 0; // 位置和尾部位置设置为0
  } 
  else // 如果L不是空链表
  {
    LNode *p = L.head, *q, *r; // 使用指针p遍历L的节点，q和r用于辅助复制节点
    r = new LNode; // 创建新节点
    assert(r != NULL); // 确保节点创建成功
    r->Data = p->Data; // 复制数据
    r->Prev = NULL; // 设置前指针为NULL
    head = r; // 设置头指针为新创建的节点
    // 遍历L的每个节点进行复制
    for (tl = 1, p = p->Nxt, q = r; p != NULL; p = p->Nxt, q = r, tl++)
    {
      r = new LNode;
      assert(r != NULL);
      r->Data = p->Data;
      r->Prev = q;
      q->Nxt = r;
    }
    tail = r; // 设置尾指针为最后一个节点
    r->Nxt = NULL; // 设置尾节点的后指针为NULL
    loc = L.loc; // 复制位置信息
    SetToLoc(loc); // 设置当前位置
    sz = L.sz; // 复制大小信息
  }
}

// 遍历链表，对每个节点的数据执行指定操作
template <class DType>
void List<DType>::Traverse(void (*DoIt)(DType *))
{
  if (Empty()) // 如果链表为空
    return; // 直接返回
  SetToHead(); // 将当前位置设置为头部
  do
    DoIt(Access()); // 对当前节点的数据执行操作
  while (Fore()); // 向前遍历链表
}

// 反向遍历链表，对每个节点的数据执行指定操作
template <class DType>
void List<DType>::RTraverse(void (*DoIt)(DType *))
{
  if (Empty()) // 如果链表为空
    return; // 直接返回
  SetToTail(); // 将当前位置设置为尾部
  do
    DoIt(Access()); // 对当前节点的数据执行操作
  while (Back()); // 向后遍历链表
}

// 判断链表中是否存在指定的数据
template <class DType>
bool List<DType>::IsIn(DType &X)
{
  if (Empty()) // 如果链表为空
    return false; // 返回false
  SetToHead(); // 将当前位置设置为头部
  do
    if (*Access() == X) // 如果找到指定的数据
      return true; // 返回true
  while (Fore()); // 向前遍历链表  overload ==
  return false; // 如果未找到指定的数据，返回false
}

// 任务优化比较功能
template <class DType>
bool taskComparator(const DType &a, const DType &b) {
    double scoreA = a.priority * 0.4 + (1.0 / a.etim) * 0.2 + std::max(a.nowtime - a.stime + a.ltime, 0.0) * 0.3 + (a.fan*1.0/maxFanout) * 0.1;
    double scoreB = b.priority * 0.4 + (1.0 / b.etim) * 0.2 + std::max(b.nowtime - b.stime + b.ltime, 0.0) * 0.3 + (b.fan*1.0/maxFanout) * 0.1;
    return scoreA > scoreB;
}

// 实现 List 中的排序功能
template <class DType>
void List<DType>::sort() {
    if (head == nullptr || head->Nxt == nullptr) return;

    bool swapped = true;
    while (swapped) {
        swapped = false;
        LNode *current = head;
        while (current != nullptr && current->Nxt != nullptr) {
            if (!taskComparator(current->Data, current->Nxt->Data)) {
                std::swap(current->Data, current->Nxt->Data);
                swapped = true;
            }
            current = current->Nxt;
        }
    }
}

// // List class  implememntation
// // Double Linked List

// #include "List.h"

// template <class DType>
// List<DType>::List()
// {
//   head = tail = curr = NULL;
//   loc = tl = sz = 0;
// } // empty list;

// template <class DType>
// List<DType>::List(List &L)
// {
//   if (L.head == NULL)
//   {
//     head = tail = curr = NULL;
//     loc = tl = sz = 0;
//   } // empty
//   else
//   {
//     LNode *p = L.head, *q, *r;
//     r = new LNode;
//     assert(r != NULL);
//     r->Data = p->Data;
//     r->Prev = NULL;
//     head = r;
//     for (tl = 1, p = p->Nxt, q = r; p != NULL; p = p->Nxt, q = r, tl++)
//     {
//       r = new LNode;
//       assert(r != NULL);
//       r->Data = p->Data;
//       r->Prev = q;
//       q->Nxt = r;
//     }
//     tail = r;
//     r->Nxt = NULL;
//     loc = L.loc;
//     SetToLoc(loc);
//     sz = L.sz;
//   }
// }

// template <class DType>
// void List<DType>::kill()
// {
//   LNode *p, *q;
//   for (p = head; p != NULL; p = q)
//   {
//     q = p->Nxt;
//     delete p;
//   } // delete the first job in list of the head
//   head = tail = curr = NULL;
//   loc = tl = sz = 0;
// }

// template <class DType>
// List<DType>::~List() { kill(); }      // virtual function sign for the icon "~"

// template <class DType>
// bool List<DType>::Empty() { return (head == NULL); }

// template <class DType>
// int List<DType>::Size() { return sz; }

// template <class DType>
// void List<DType>::SetToHead()
// {
//   curr = head;
//   loc = (head == NULL) ? 0 : 1;         // set the value of location as 0 if head point is NULL or set it as 1 if head point is not NULL else
// }

// template <class DType>
// void List<DType>::SetToTail()
// {
//   curr = tail;
//   loc = (head == NULL) ? 0 : tl;
// }

// template <class DType>
// bool List<DType>::SetToLoc(unsigned int i)
// {
//   if ((head == NULL) || (i > tl))
//     return false;
//   for (; loc < i; loc++)
//     curr = curr->Nxt;
//   for (; loc > i; loc--)
//     curr = curr->Prev;
//   return true;
// }

// template <class DType>
// bool List<DType>::AtHead() { return ((curr == NULL) || (curr->Prev == NULL)); }

// template <class DType>
// bool List<DType>::AtTail() { return ((curr == NULL) || (curr->Nxt == NULL)); }

// template <class DType>
// unsigned int List<DType>::Where() { return loc; }

// template <class DType>
// bool List<DType>::Fore() // move foreward   前移
// {
//   if ((curr == NULL) || (curr->Nxt == NULL))
//     return false;
//   curr = curr->Nxt;
//   loc++;
//   return true;
// }

// template <class DType>
// bool List<DType>::Back() // move backward    后移
// {
//   if ((curr == NULL) || (curr->Prev == NULL))
//     return false;
//   curr = curr->Prev;
//   loc--;
//   return true;
// }

// template <class DType> // at curr; curr moved forward
// void List<DType>::Insert(DType &D)
// {
//   LNode *p;
//   p = new LNode;
//   assert(p != NULL);
//   p->Data = D;
//   if (head == NULL)
//   {
//     head = curr = tail = p;
//     loc = tl = sz = 1;
//     p->Nxt = p->Prev = NULL;
//   }
//   else
//   {
//     p->Nxt = curr->Nxt;
//     p->Prev = curr;
//     if (curr->Nxt != NULL)
//       (curr->Nxt)->Prev = p;
//     else
//       tail = p;
//     curr->Nxt = p;
//     curr = p;
//     loc++;
//     tl++;
//     sz++;
//   }
// }

// template <class DType>
// DType *List<DType>::Access() // curr
// {
//   if (curr == NULL)
//     return NULL;
//   return &(curr->Data);
// }

// template <class DType>
// void List<DType>::EnQueue(DType &D) // loc, curr unchanged
// {
//   LNode *p;
//   p = new LNode;  
//   assert(p != NULL);  //检查内存分配是否成功
//   p->Data = D;  //将形参数据赋值给结点数据段
//   p->Nxt = head;    //将新结点的下一个指针设置为当前头结点
//   p->Prev = NULL;   //将新结点的前一个指针设置为NULL
//   if (head == NULL)  //检查链表是否为空
//   {
//     head = curr = tail = p;   //若为空 则将head curr tail都设置为新结点
//     loc = tl = sz = 1;  //更新loc、tl和sz为1
//   }
//   else
//   {
//     head = head->Prev = p;  //若链表不为空 则更新头结点和loc指针
//     loc++;
//     tl++;
//     sz++;
//   }
// }

// template <class DType>
// void List<DType>::DeQueue() // loc curr changed
// {
//   SetToTail();
//   Remove();
// }

// template <class DType>
// bool List<DType>::Remove() // curr -- move one forward
// {
//   if (head == NULL)
//     return false;
//   LNode *p = curr;
//   if (p->Prev == NULL)
//   {
//     head = curr = p->Nxt;
//     loc = (head == NULL) ? 0 : 1;
//   }
//   else
//   {
//     curr = p->Prev;
//     curr->Nxt = p->Nxt;
//     loc--;
//   }
//   if (p->Nxt == NULL)
//     tail = p->Prev;
//   else
//     (p->Nxt)->Prev = p->Prev;
//   delete p;
//   tl--;
//   sz--;
//   return true;
// }

// template <class DType>
// void List<DType>::operator=(List &L)
// {
//   kill(); // rest is copied from copy constructor
//   if (L.head == NULL)
//   {
//     head = tail = curr = NULL;
//     loc = tl = 0;
//   } // empty
//   else
//   {
//     LNode *p = L.head, *q, *r;
//     r = new LNode;
//     assert(r != NULL);
//     r->Data = p->Data;
//     r->Prev = NULL;
//     head = r;
//     for (tl = 1, p = p->Nxt, q = r; p != NULL; p = p->Nxt, q = r, tl++)
//     {
//       r = new LNode;
//       assert(r != NULL);
//       r->Data = p->Data;
//       r->Prev = q;
//       q->Nxt = r;
//     }
//     tail = r;
//     r->Nxt = NULL;
//     loc = L.loc;
//     SetToLoc(loc);
//     sz = L.sz;
//   }
// }

// template <class DType>
// void List<DType>::Traverse(void (*DoIt)(DType *))
// {
//   if (Empty())
//     return;
//   SetToHead();
//   do
//     DoIt(Access());
//   while (Fore());
// }

// template <class DType>
// void List<DType>::RTraverse(void (*DoIt)(DType *))
// {
//   if (Empty())
//     return;
//   SetToTail();
//   do
//     DoIt(Access());
//   while (Back());
// }

// template <class DType>
// bool List<DType>::IsIn(DType &X)
// {
//   if (Empty())
//     return false;
//   SetToHead();
//   do
//     if (*Access() == X)
//       return true;
//   while (Fore()); // overload ==
//   return false;
// }
