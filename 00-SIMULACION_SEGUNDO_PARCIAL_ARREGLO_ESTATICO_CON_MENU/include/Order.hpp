#ifndef ORDER_HPP
#define ORDER_HPP

#include <iostream>
#include "Article.hpp"
#include "Customer.hpp"
#include "constants.hpp"
#include <string>

using namespace std;

class Order
{
    public:
        Order(string code, Customer* customer);
        ~Order(); //Destructor
        string getCode();
        void add(Article* _article);
        void show();
    private:
        string code;
        Customer* customer;
        Article* articles[MAX_ITEMS];  // Arreglo fijo de MAX_ITEMS punteros a Article
        int numArticles;
};

#endif