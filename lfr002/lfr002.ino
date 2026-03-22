int n = 2;
int p[3];
int k =0;

class ll{
  public:
  short o,ps = 0,e = 0;
  void data(int a){
    this->o = a;
    getdata();
  }
  void getdata(){
    Serial.println(this -> o);
  }
  ll* nextnode = nullptr, *prevnode = nullptr, *r = nullptr, *l = nullptr, *f = nullptr;
  void addnode(ll* node, ll* newnode, int z){
        node->nextnode = newnode;
        newnode->prevnode = node;
        node->nextnode->data(z);
  }
};

class motors{
  public:
  void dec(int o){
    if ( o == 1){
      right();
    }
    else if( o == 0){
      reverse();
    }
    else if ( o == 4){
        left();
    }
  }
  void right(){
    Serial.println("right");
  }
  void front(){
    Serial.println("front");
  }
  void reverse(){
    Serial.println("reverse");
  }
  void left(){
    Serial.println("left");
  }
};
ll* head;
ll* node;
motors* motor;
void setup(){
  k = 5;
  for(int i = 0; i<3; i++){
    p[i] = k;
    pinMode(p[i], INPUT);
    k++;
  }
  Serial.begin(9600);
  head = new ll();
  head->data(1);
  node = head;
  motor = new motors();
}

void loop(){
  k = 1;
  ll* newnode = new ll();
  if (digitalRead(p[2]) == HIGH){
    node->ps++;
    node->l = newnode;
    node->addnode(node, newnode, 4);
  }  
  else if ( digitalRead(p[0]) == HIGH){
    node->ps++;
    node->r = newnode;
    node->addnode(node, newnode, 1);
  }
  else if ( digitalRead(p[1]) == HIGH && node ->ps != 0 ) {
    node->ps++;
    node->f = newnode;
    node->addnode(node, newnode, 2);
  }
  else if ( digitalRead(p[1]) == HIGH && node ->ps == 0 ){
    motor -> front();
  }
  else{
    node->data(0);
  }
  motor->dec( node -> o);
  node = node -> nextnode;
}