template <typename T>

Queue<T>::Queue(){
    
    frontNode = nullptr;
    rearNode = nullptr;
    itemCount = 0;

}

template <typename T>
Queue<T>::~Queue(){
    while(!isEmpty()){
       
        dequeue();
    
    }

}

template <typename T>
void Queue<T>::enqueue(T value){
    
    Node* newNode = new Node(value);

    if(rearNode == nullptr){
      
        frontNode = newNode;
        rearNode = newNode;
        itemCount++;
      
        return;
    
    }

    rearNode->next = newNode;
    rearNode = newNode;
    itemCount++;

}

template <typename T>
T Queue<T>::dequeue(){
    if(isEmpty()){
      
        return T();
    
    }

    Node* temp = frontNode;
    T value = temp->data;

    frontNode = frontNode->next;

    if(frontNode == nullptr){
        
        rearNode = nullptr;
    }

    delete temp;
    itemCount--;
    return value;
}

template <typename T>
bool Queue<T>::isEmpty() const{
    
    
    return frontNode == nullptr;

}

template <typename T>
int Queue<T>::size() const{

    return itemCount;
}
