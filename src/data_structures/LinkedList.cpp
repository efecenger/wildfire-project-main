template <typename T>


LinkedList<T>::LinkedList(){

    head = nullptr;
    itemCount = 0;

}

template <typename T>
LinkedList<T>::~LinkedList(){
    Node* current = head;

    while(current != nullptr){
        
        Node* temp = current;
        current = current->next;
        
        delete temp;
    
    }


}

template <typename T>
void LinkedList<T>::push_back(T value){
    
    Node* newNode = new Node(value);

    if(head == nullptr){
      
        head = newNode;
        itemCount++;
      
        return;
    
    }

    Node* current = head;
    while(current->next != nullptr){
        
        current = current->next;
    
    
    }

    current->next = newNode;
    
    itemCount++;
}

template <typename T>
T& LinkedList<T>::get(int index){
    
    
    if(index < 0 || index >= itemCount){
    
        throw std::out_of_range(" LinkedList index is out of range.");
    
    }

    Node* current = head;
    
    for(int i = 0; i < index; i++){
        
        current = current->next;
    
    }

    return current->data;

}

template <typename T>
const T& LinkedList<T>::get(int index) const{
    
    if(index < 0 || index >= itemCount){
       
        throw std::out_of_range(" Linked List index is out of range.");
    
    }

    Node* current = head;
    
    for(int i = 0 ; i < index ; i++){
        
        current = current->next;
    
    }

    return current->data;

}

template <typename T>

bool LinkedList<T>::isEmpty() const{
   
    return head == nullptr;

}

template <typename T>
int LinkedList<T>::size() const{
    
    return itemCount;

}

template <typename T>
void LinkedList<T>::print() const{
    
    Node* current = head;

    while(current != nullptr){
        
        std::cout << current->data << " ";
        
        current = current->next;
    
    }

    std::cout << std::endl;

}
