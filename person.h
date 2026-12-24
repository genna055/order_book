//
// Created by Lorenzo Gennari on 24/12/26.
//
#include<vector>

#ifndef ORDER_BOOK_PERSON_H
#define ORDER_BOOK_PERSON_H


class person {
private:
    int id;
    vector<pair<float, float >> mybuy,mysell;
   // vector<pair<string,pair<float,float>>> portfolio;
public:
    //person(int id,vector<int> mybuy,vector<int>mysell,vector<pair<string,pair<float,float>>> portfolio);
     void add_buy(float price,float quantity) ;
    void add_sell(float price,float quantity) ;
    void trade_buy(float price, float quantity);
    void trade_sell(float price, float quantity);
};


#endif //ORDER_BOOK_PERSON_H
