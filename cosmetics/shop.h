#ifndef SHOP_H
#define SHOP_H

#define NAME_LEN  100   /* максимум символов в названии товара */
#define BRAND_LEN 60    /* максимум символов в названии бренда */

typedef struct product {
    char   name[NAME_LEN];    
    char   brand[BRAND_LEN]; 
    int    expiry_year;       
    double price;             
    int    quantity;          
    struct product* next;     
} product;

typedef struct list {
    product* first;
    product* last;
    int n;
} list;

void initList(list* shop);                          
void pushList(list* shop, product data);           
int  lenghtList(list* shop);                        
product* getList(list* shop, int index);            
int  eraseList(list* shop, int index);              
void clearList(list* shop);                         

int loadList(list* shop, const char* filename);    
int saveList(list* shop, const char* filename);     

void printProduct(product* p, int number);     
void printList(list* shop);                         
void searchBrand(list* shop, const char* text);     
void searchPrice(list* shop, double min, double max); 

void   readLine(const char* prompt, char* buf, int size); 
int    readInt(const char* prompt);                       
double readDouble(const char* prompt);                    
product readProduct(void);                                
void   editProduct(product* p);                           

#endif
