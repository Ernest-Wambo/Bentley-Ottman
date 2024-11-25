#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "util.h"
#include "rational.h"
#include "list.h"
#include "tree.h"
#include "geometry.h"
#include "algo.h"


/////////////////////////////////////////////////////////////////////////////
/////////////////////////////// TEST RATIONAL ///////////////////////////////
/////////////////////////////////////////////////////////////////////////////
static int test_get_numerator()
{
	struct Rational r;
	r.numerator = 1;
	if (r.numerator == get_numerator(r))
	{
		printf("get_numerator test passed\n");
		return 0;
	}
	else
	{
		printf("problem get_numerator \n");
		return 1;
	}
}
static int test_get_denominator()
{
	struct Rational r;
	r.denominator = 2;
	if (r.denominator == get_denominator(r))
	{
		printf("get_denominator test passed \n");
		return 0;
	}
	else
	{
		printf("problem get_denominator \n");
		return 1;
	}
}
static int test_set_numerator()
{
	struct Rational r;
	r.numerator = 1;
	set_numerator(&r, 3);
	if (r.numerator != 3)
	{
		printf("problem set_numerator \n");
		return 1;
	}
	else
	{
		printf("set_numerator test passed \n");
		return 0;
	}
}
static int test_set_denominator()
{
	struct Rational r;
	r.denominator = 1;
	set_denominator(&r, 3);
	if (r.denominator != 3)
	{
		printf("problem set_denominator \n");
		return 1;
	}
	else
	{
		printf("set_denominator test passed \n");
		return 0;
	}
}

static int test_simplify()
{
  	int problem=0;
	struct Rational r;
    set_numerator(&r,0);
	set_denominator(&r,0);
	simplify(&r);
    if (get_denominator(r)!=1){
      problem = 1;
      printf("problem simplify with num=0, denom=0\n");
      }
	set_numerator(&r,10);
	set_denominator(&r,2);
    simplify(&r);
    if (get_numerator(r)!=5 || get_denominator(r)!=1){
    	problem = 1;
    	printf("problem simplify with double positives\n");
    }
	set_numerator(&r,11);
	set_denominator(&r,2);
	simplify(&r);
	if (get_numerator(r)!=11 || get_denominator(r)!=2){
		problem = 1;
		printf("problem simplify with double positives where gcd is 1\n");
  	}
	set_numerator(&r,-10);
	set_denominator(&r,2);
	simplify(&r);
	if (get_numerator(r)!=-5 || get_denominator(r)!=1){
		problem = 1;
		printf("problem simplify with a negative rational\n");
    }

	set_numerator(&r,-11);
	set_denominator(&r,2);
	simplify(&r);
	if (get_numerator(r)!=-11 || get_denominator(r)!=2){
		problem = 1;
		printf("problem simplify with a negative rational where gcd is 1\n");
    }
    if (problem==0)
     	printf("simplify test passed\n");
    else
    	printf("simplify test failed\n");
    return 0;
}

int test_gt(){
  	int problem=0;
	struct Rational r1;
	set_numerator(&r1,10);
	set_denominator(&r1,1);
	struct Rational r2;
	set_numerator(&r2,10);
	set_denominator(&r2,2);
    if (gt(r1,r2)==0){
      problem=1;
      printf("problem gt with bigger rational on the left\n");
    }
    if (gt(r2,r1)==1){
      problem=1;
      printf("problem gt with bigger rational on the right\n");
    }
	set_numerator(&r2,-10);
	set_denominator(&r2,1);
    if (gt(r1,r2)==0){
      problem=1;
      printf("problem gt with negative rational on the right\n");
    }
	if (gt(r2,r1)==1){
		problem=1;
		printf("problem gt with negative rational on the left\n");
	}
	set_numerator(&r1,-10);
	set_denominator(&r1,2);
    if (gt(r1,r2) == 0){
      problem=1;
      printf("problem gt with double negative rational with the bigger on the left\n");
      }
	if (gt(r2,r1) == 1){
		problem=1;
		printf("problem gt with double negative rational with the bigger on the right\n");
	}
    set_numerator(&r2,-10);
	set_denominator(&r2,2);
    if (gt(r1,r2)==1){
      problem=1;
      printf("problem gt with equals double negative rational\n");
    }
    set_numerator(&r2,10);
	set_numerator(&r1,10);
  	if (gt(r1,r2)==1){
  		problem=1;
  		printf("problem gt with equals rational\n");
  	}
	if (problem==0)
		printf("gt test passed\n");
	else
		printf("gt test failed\n");
	return 0;
}
int test_lt(){
	int problem=0;
	struct Rational r1;
	set_numerator(&r1,10);
	set_denominator(&r1,1);
	struct Rational r2;
	set_numerator(&r2,10);
	set_denominator(&r2,2);
	if (lt(r1,r2)==0){
		problem=1;
		printf("problem lt with bigger rational on the left\n");
	}
	if (lt(r2,r1)==1){
		problem=1;
		printf("problem lt with bigger rational on the right\n");
	}
	set_numerator(&r2,-10);
	set_denominator(&r2,1);
	if (lt(r1,r2)==0){
		problem=1;
		printf("problem lt with negative rational on the right\n");
	}
	if (lt(r2,r1)==1){
		problem=1;
		printf("problem lt with negative rational on the left\n");
	}
	set_numerator(&r1,-10);
	set_denominator(&r1,2);
	if (lt(r1,r2) == 0){
		problem=1;
		printf("problem lt with double negative rational with the bigger on the left\n");
	}
	if (lt(r2,r1) == 1){
		problem=1;
		printf("problem lt with double negative rational with the bigger on the right\n");
	}
    set_numerator(&r2,-10);
	set_denominator(&r2,2);
    if (lt(r1,r2)==0){
      problem=1;
      printf("problem lt with equals double negative rational\n");
    }
    set_numerator(&r2,10);
	set_numerator(&r1,10);
  	if (lt(r1,r2)==0){
  		problem=1;
  		printf("problem lt with equals rational\n");
  	}
    if (problem==0)
		printf("lt test passed\n");
	else
		printf("lt test failed\n");
	return 0;






    // faire avec les deux égaux
}

//int test_gte(){

////////////////////////////////////////////////////////////////////////////
///////////////////////////////// TEST LIST /////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
/*
static int compare_lists(struct list_t * l1, void * l2[], unsigned int size) {
	if (get_list_size(l1) != size)
		return 0;

	if (get_list_size(l1) != 0 && get_list_head(l1) == NULL)
		return 0;

	if (get_list_head(l1) == NULL)
		return 1;

	struct list_node_t * curr = get_list_head(l1);
	unsigned int i = 0;
	while (curr != NULL && l2) {
		if (get_list_node_data(curr) != l2[i])
			return 0;
		curr = get_successor(curr);
		i++;
	}

	curr = get_list_tail(l1);
	i = size-1;
	while (curr != NULL && l2) {
		if (get_list_node_data(curr) != l2[i])
			return 0;
		curr = get_predecessor(curr);
		i--;
	}
	return 1;
}

void test_list_insert_last() {
	int * i1 = malloc(sizeof(int));
	int * i2 = malloc(sizeof(int));
	int * i3 = malloc(sizeof(int));
	*i1 = 1;
	*i2 = 2;
	*i3 = 3;

	struct list_t * L = new_list();
	int * tab[3];
	tab[0] = i1; tab[1] = i2; tab[2] = i3;

	list_insert_last(L, i1);
	if (compare_lists(L, (void*) tab, 1) == 0) printf("problème");
	list_insert_last(L, i2);
	if (compare_lists(L, (void*) tab, 2) == 0) printf("problème");
	list_insert_last(L, i3);
	if (compare_lists(L, (void*) tab, 3) == 0) printf("problème");
}
*/
///////////////////////////////////////////////////////////////////////
//////////////////////////////// MAIN /////////////////////////////////
///////////////////////////////////////////////////////////////////////

int main(int argc, char*argv[]) {
	//test_list_insert_last();
	test_get_denominator();
    test_set_denominator();
   	test_simplify();
    test_gt();
    test_lt();
}