#include <stdio.h>
#include <stdlib.h>
#include<string.h>
#include "../include/util.h"
#include "../include/tree.h"
#include "../include/geometry.h"
#include<assert.h>
#include "../include/rational.h"
#include "../include/list.h"
#include "../include/algo.h"

/////////////////////////////////////////////////////////////////////////////
/////////////////////////////// TEST RATIONAL ///////////////////////////////
/////////////////////////////////////////////////////////////////////////////
void test_get_numerator()
{

	struct Rational r;
	r.numerator = 1;
	if (r.numerator == get_numerator(r))
	{
		printf("get_numerator test passed\n");
	}
	else
	{
		printf("problem get_numerator \n");
	}
}
void test_get_denominator()
{
	struct Rational r;
	r.denominator = 2;
	if (r.denominator == get_denominator(r))
	{
		printf("get_denominator test passed \n");
	}
	else
	{
		printf("problem get_denominator \n");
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
void test_set_denominator()
{
	struct Rational r;
	r.denominator = 1;
	set_denominator(&r, 3);
	if (r.denominator != 3)
	{
		printf("problem set_denominator \n");
	}
	else
	{
		printf("set_denominator test passed \n");
	}
}

void test_simplify()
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
}

void test_gt(){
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
}
void test_lt(){
	int problem=0;
	struct Rational r1;
	set_numerator(&r1,10);
	set_denominator(&r1,1);
	struct Rational r2;
	set_numerator(&r2,10);
	set_denominator(&r2,2);
	if (lt(r1,r2)==1){
		problem=1;
		printf("problem lt with bigger rational on the left\n");
	}
	if (lt(r2,r1)==0){
		problem=1;
		printf("problem lt with bigger rational on the right\n");
	}
	set_numerator(&r2,-10);
	set_denominator(&r2,1);
	if (lt(r1,r2)==1){
		problem=1;
		printf("problem lt with negative rational on the right\n");
	}
	if (lt(r2,r1)==0){
		problem=1;
		printf("problem lt with negative rational on the left\n");
	}
	set_numerator(&r1,-10);
	set_denominator(&r1,2);
	if (lt(r1,r2) == 1){
		problem=1;
		printf("problem lt with double negative rational with the bigger on the left\n");
	}
	if (lt(r2,r1) == 0){
		problem=1;
		printf("problem lt with double negative rational with the bigger on the right\n");
	}
    set_numerator(&r2,-10);
	set_denominator(&r2,2);
    if (lt(r1,r2)==1){
      problem=1;
      printf("problem lt with equals double negative rational\n");
    }
    set_numerator(&r2,10);
	set_numerator(&r1,10);
  	if (lt(r1,r2)==1){
  		problem=1;
  		printf("problem lt with equals rational\n");
  	}
    if (problem==0)
		printf("lt test passed\n");
	else
		printf("lt test failed\n");
}

void test_gte(){
  	int problem=0;
	struct Rational r1;
	set_numerator(&r1,10);
	set_denominator(&r1,1);
	struct Rational r2;
	set_numerator(&r2,10);
	set_denominator(&r2,2);
    if (gte(r1,r2)==0){
      problem=1;
      printf("problem gte with bigger rational on the left\n");
    }
    if (gte(r2,r1)==1){
      problem=1;
      printf("problem gte with bigger rational on the right\n");
    }
	set_numerator(&r2,-10);
	set_denominator(&r2,1);
    if (gte(r1,r2)==0){
      problem=1;
      printf("problem gte with negative rational on the right\n");
    }
	if (gte(r2,r1)==1){
		problem=1;
		printf("problem gte with negative rational on the left\n");
	}
	set_numerator(&r1,-10);
	set_denominator(&r1,2);
    if (gte(r1,r2) == 0){
      problem=1;
      printf("problem gte with double negative rational with the bigger on the left\n");
      }
	if (gte(r2,r1) == 1){
		problem=1;
		printf("problem gte with double negative rational with the bigger on the right\n");
	}
    set_numerator(&r2,-10);
	set_denominator(&r2,2);
    if (gte(r1,r2)==0){
      problem=1;
      printf("problem gte with equals double negative rational\n");
    }
    set_numerator(&r2,10);
	set_numerator(&r1,10);
  	if (gte(r1,r2)==0){
  		problem=1;
  		printf("problem gte with equals rational\n");
  	}
	if (problem==0)
		printf("gte test passed\n");
	else
		printf("gte test failed\n");
}
void test_lte(){
	int problem=0;
	struct Rational r1;
	set_numerator(&r1,10);
	set_denominator(&r1,1);
	struct Rational r2;
	set_numerator(&r2,10);
	set_denominator(&r2,2);
	if (lte(r1,r2)==1){
		problem=1;
		printf("problem lte with bigger rational on the left\n");
	}
	if (lte(r2,r1)==0){
		problem=1;
		printf("problem lte with bigger rational on the right\n");
	}
	set_numerator(&r2,-10);
	set_denominator(&r2,1);
	if (lte(r1,r2)==1){
		problem=1;
		printf("problem lte with negative rational on the right\n");
	}
	if (lte(r2,r1)==0){
		problem=1;
		printf("problem lte with negative rational on the left\n");
	}
	set_numerator(&r1,-10);
	set_denominator(&r1,2);
	if (lte(r1,r2) == 1){
		problem=1;
		printf("problem lte with double negative rational with the bigger on the left\n");
	}
	if (lte(r2,r1) == 0){
		problem=1;
		printf("problem lte with double negative rational with the bigger on the right\n");
	}
    set_numerator(&r2,-10);
	set_denominator(&r2,2);
    if (lte(r1,r2)==0){
      problem=1;
      printf("problem lte with equals double negative rational\n");
    }
    set_numerator(&r2,10);
	set_numerator(&r1,10);
  	if (lte(r1,r2)==0){
  		problem=1;
  		printf("problem lte with equals rational\n");
  	}
    if (problem==0)
		printf("lte test passed\n");
	else
		printf("lte test failed\n");
}

void test_eq(){
	int problem=0;
	struct Rational r1;
	set_numerator(&r1,10);
	set_denominator(&r1,1);
	struct Rational r2;
	set_numerator(&r2,10);
	set_denominator(&r2,2);
	if (eq(r1,r2)==1){
		problem=1;
		printf("problem eq with bigger rational on the left\n");
	}
	if (eq(r2,r1)==1){
		problem=1;
		printf("problem eq with bigger rational on the right\n");
	}
	set_numerator(&r2,-10);
	set_denominator(&r2,1);
	if (eq(r1,r2)==1){
		problem=1;
		printf("problem eq with negative rational on the right\n");
	}
	if (eq(r2,r1)==1){
		problem=1;
		printf("problem eq with negative rational on the left\n");
	}
	set_numerator(&r1,-10);
	set_denominator(&r1,2);
	if (eq(r1,r2) == 1){
		problem=1;
		printf("problem eq with double negative rational with the bigger on the left\n");
	}
	if (eq(r2,r1) == 1){
		problem=1;
		printf("problem eq with double negative rational with the bigger on the right\n");
	}
    set_numerator(&r2,-10);
	set_denominator(&r2,2);
    if (eq(r1,r2)==0){
      problem=1;
      printf("problem eq with equals double negative rational\n");
    }
    set_numerator(&r2,10);
	set_numerator(&r1,10);
  	if (eq(r1,r2)==0){
  		problem=1;
  		printf("problem eq with equals rational\n");
  	}
    if (problem==0)
		printf("eq test passed\n");
	else
		printf("eq test failed\n");
}

void test_neq(){
	int problem=0;
	struct Rational r1;
	set_numerator(&r1,10);
	set_denominator(&r1,1);
	struct Rational r2;
	set_numerator(&r2,10);
	set_denominator(&r2,2);
	if (neq(r1,r2)==0){
		problem=1;
		printf("problem neq with bigger rational on the left\n");
	}
	if (neq(r2,r1)==0){
		problem=1;
		printf("problem neq with bigger rational on the right\n");
	}
	set_numerator(&r2,-10);
	set_denominator(&r2,1);
	if (neq(r1,r2)==0){
		problem=1;
		printf("problem neq with negative rational on the right\n");
	}
	if (neq(r2,r1)==0){
		problem=1;
		printf("problem neq with negative rational on the left\n");
	}
	set_numerator(&r1,-10);
	set_denominator(&r1,2);
	if (neq(r1,r2) == 0){
		problem=1;
		printf("problem neq with double negative rational with the bigger on the left\n");
	}
	if (neq(r2,r1) == 0){
		problem=1;
		printf("problem neq with double negative rational with the bigger on the right\n");
	}
    set_numerator(&r2,-10);
	set_denominator(&r2,2);
    if (neq(r1,r2)==1){
      problem=1;
      printf("problem neq with equals double negative rational\n");
    }
    set_numerator(&r2,10);
	set_numerator(&r1,10);
  	if (neq(r1,r2)==1){
  		problem=1;
  		printf("problem neq with equals rational\n");
  	}
    if (problem==0)
		printf("neq test passed\n");
	else
		printf("neq test failed\n");
}

void test_radd(){
  int problem=0;
  struct Rational r1,r2,r3;
  set_numerator(&r1,5);
  set_denominator(&r1,2);
  set_numerator(&r2,1);
  set_denominator(&r2,1);
  r3=radd(r1,r2);
  if(r3.numerator!=7 ||r3.denominator!=2){
    problem=1;
    printf("problem radd with double positive rational\n");
    }
  set_numerator(&r1,-5);
  r3=radd(r1,r2);
  if(r3.numerator!=-3 ||r3.denominator!=2){
    problem=1;
    printf("problem radd with one negative rational\n");
    }
  set_numerator(&r2,-1);
  r3=radd(r1,r2);
  if(r3.numerator!=-7 ||r3.denominator!=2){
    problem=1;
    printf("problem radd with double negative rational\n");
    }
  if (problem==1)
    printf("radd test failed\n");
  else
    printf("radd test passed\n");
  }

void test_rsub(){
  int problem=0;
  struct Rational r1,r2,r3;
  set_numerator(&r1,5);
  set_denominator(&r1,2);
  set_numerator(&r2,1);
  set_denominator(&r2,1);
  r3=rsub(r1,r2);
  if (r3.numerator!=3 || r3.denominator!=2){
    problem=1;
    printf("problem rsub with double postive retional with the biggest on the left\n");
    }
  r3=rsub(r2,r1);
  if (r3.numerator!=-3 || r3.denominator!=2){
    problem=1;
    printf("problem rsub with double postive retional with the biggest on the right\n");
    }
  set_numerator(&r1,-5);
  r3=rsub(r1,r2);
  if(r3.numerator!=-7 || r3.denominator!=2){
    problem=1;
    printf("problem rsub with negative rational on the left\n");
    }
  r3=rsub(r2,r1);
  if(r3.numerator!=7 || r3.denominator!=2){
    problem=1;
    printf("problem rsub with negative rational on the right\n");
    }
  set_numerator(&r2,-1);
  r3=rsub(r1,r2);
  if(r3.numerator!=-3 || r3.denominator!=2){
    problem=1;
    printf("problem rsub with negatives rationals with the biggest on the right\n");
    }
  r3=rsub(r2,r1);
  if(r3.numerator!=3 || r3.denominator!=2){
    problem=1;
    printf("problem rsub with negatives rationals with the biggest on the left\n");
    }
  set_numerator(&r2,-5);
  set_denominator(&r2,2);
  r3=rsub(r2,r1);
  if(r3.numerator!=0 || r3.denominator!=1){
    problem=1;
    printf("problem rsub with equals negatives rationals\n");
    }
  set_numerator(&r1,5);
  set_numerator(&r2,5);
  r3=rsub(r2,r1);
  if(r3.numerator!=0 || r3.denominator!=1){
    problem=1;
    printf("problem rsub with equals positives rationals\n");
    }
  if (problem==1)
    printf("rsub test failed\n");
  else
    printf("rsub test passed\n");
}

void test_rdiv(){
  int problem=0;
  struct Rational r1,r2,r3;
  set_numerator(&r1,10);
  set_denominator(&r1,3);
  set_numerator(&r2,0);
  set_denominator(&r2,2);
  r3=rdiv(r2,r1);
  if(r3.numerator!=0||r3.denominator!=1){
    problem=1;
    printf("problem rdiv with 0 being divided by something\n");
    }
   set_numerator(&r2,4);
   r3=rdiv(r1,r2);
  if(r3.numerator!=5||r3.denominator!=3){
    problem=1;
    printf("problem rdiv with positives rational with the biggest one on the left\n");
    }
  r3=rdiv(r2,r1);
  if(r3.numerator!=3||r3.denominator!=5){
    problem=1;
    printf("problem rdiv with positives rational with the biggest one on the right\n");
    }
  set_numerator(&r1,-10);
  r3=rdiv(r1,r2);
  if(r3.numerator!=-5||r3.denominator!=3){
    problem=1;
    printf("problem rdiv with negative rational on the left\n");
    }
  r3=rdiv(r2,r1);
  if(r3.numerator!=-3||r3.denominator!=5){
    problem=1;
    printf("problem rdiv with negative rational on the right\n");
    }
  set_numerator(&r2,-4);
  r3=rdiv(r1,r2);
  if(r3.numerator!=5||r3.denominator!=3){
    problem=1;
    printf("problem rdiv with double negative rational with the biggest on the right\n");
    }
  r3=rdiv(r2,r1);
  if(r3.numerator!=3||r3.denominator!=5){
    problem=1;
    printf("problem rdiv with double negative rational with the biggest on the left\n");
    }
  r3=rdiv(r1,r1);
  if(r3.numerator!=1||r3.denominator!=1){
    problem=1;
    printf("problem rdiv with equals negative rational\n");
    }
  r3=rdiv(r1,r1);
  set_numerator(&r1,10);
  if(r3.numerator!=1||r3.denominator!=1){
    problem=1;
    printf("problem rdiv with equals rational\n");
    }
  if(problem==1)
    printf("rdiv test failed\n");
  else
    printf("rdiv test paseed\n");
}

void test_rmul(){
  int problem=0;
  struct Rational r1,r2,r3;
  set_numerator(&r1,10);
  set_denominator(&r1,3);
  set_numerator(&r2,0);
  set_denominator(&r2,4);
  r3=rmul(r2,r1);
  if(r3.numerator!=0||r3.denominator!=1){
    problem=1;
    printf("problem rmul with a 0 and a positive rational\n");
    }
  set_numerator(&r1,-10);
  r3=rmul(r1,r2);
  if(r3.numerator!=0||r3.denominator!=1){
    problem=1;
    printf("problem rmul with a 0 and a negative rational\n");
    }
  set_numerator(&r2,8);
  r3=rmul(r1,r2);
  if(r3.numerator!=-20||r3.denominator!=3){
    problem=1;
    printf("problem rmul with a negative rational\n");
    }
  set_numerator(&r2,-8);
  r3=rmul(r1,r2);
  if(r3.numerator!=20||r3.denominator!=3){
    problem=1;
    printf("problem rmul with double negative rational\n");
    }
  set_numerator(&r2,8);
  set_numerator(&r1,10);
  r3=rmul(r1,r2);
  if(r3.numerator!=20||r3.denominator!=3){
    problem=1;
    printf("problem rmul with double positive rational\n");
    }
  if(problem==1)
    printf("rmul test failed\n");
  else
    printf("rmul test paseed\n");
  }

void test_rmin(){
  int problem=0;
  struct Rational r1,r2,r3;
  set_numerator(&r1,10);
  set_numerator(&r2,8);
  set_denominator(&r1,3);
  set_denominator(&r2,4);
  r3=rmin(r1,r2);
  if(r3.numerator!=r2.numerator ||r3.denominator!=r2.denominator){
    problem=1;
    printf("problem rmin with double positive rational with the smallest on the right\n");
  }
  r3=rmin(r2,r1);
  if(r3.numerator!=r2.numerator ||r3.denominator!=r2.denominator){
    problem=1;
    printf("problem rmin with double positive rational with the smallest on the left\n");
  }
  set_numerator(&r1,-10);
  r3=rmin(r1,r2);
  if(r3.numerator!=r1.numerator ||r3.denominator!=r1.denominator){
    problem=1;
    printf("problem rmin with negative rational on the left\n");
  }
  r3=rmin(r2,r1);
  if(r3.numerator!=r1.numerator ||r3.denominator!=r1.denominator){
    problem=1;
    printf("problem rmin with negative rational on the right\n");
  }
  set_numerator(&r2,-8);
  r3=rmin(r1,r2);
  if(r3.numerator!=r1.numerator ||r3.denominator!=r1.denominator){
    problem=1;
    printf("problem rmin with double negative rational with smallest on the left\n");
  }
  r3=rmin(r2,r1);
  if(r3.numerator!=r1.numerator ||r3.denominator!=r1.denominator){
    problem=1;
    printf("problem rmin with double negative rational with smallest on the right\n");
  }
  r3=rmin(r2,r2);
  if(r3.numerator!=r2.numerator ||r3.denominator!=r2.denominator){
    problem=1;
    printf("problem rmin with equals negative rational\n");
  }
  set_numerator(&r2,8);
  r3=rmin(r2,r2);
  if(r3.numerator!=r2.numerator ||r3.denominator!=r2.denominator){
    problem=1;
    printf("problem rmin with equals positive rational\n");
  }
  if(problem==1)
    printf("test rmin failed\n");
  else
    printf("test rmin passed\n");
  }

void test_rmax(){
  int problem=0;
  struct Rational r1,r2,r3;
  set_numerator(&r1,10);
  set_numerator(&r2,8);
  set_denominator(&r1,3);
  set_denominator(&r2,4);
  r3=rmax(r1,r2);
  if(r3.numerator!=r1.numerator ||r3.denominator!=r1.denominator){
    problem=1;
    printf("problem rmax with double positive rational with the biggest on the left\n");
  }
  r3=rmax(r2,r1);
  if(r3.numerator!=r1.numerator ||r3.denominator!=r1.denominator){
    problem=1;
    printf("problem rmax with double positive rational with the biggest on the right\n");
  }
  set_numerator(&r1,-10);
  r3=rmax(r1,r2);
  if(r3.numerator!=r2.numerator ||r3.denominator!=r2.denominator){
    problem=1;
    printf("problem rmax with negative rational on the left\n");
  }
  r3=rmax(r2,r1);
  if(r3.numerator!=r2.numerator ||r3.denominator!=r2.denominator){
    problem=1;
    printf("problem rmax with negative rational on the right\n");
  }
  set_numerator(&r2,-8);
  r3=rmax(r1,r2);
  if(r3.numerator!=r2.numerator ||r3.denominator!=r2.denominator){
    problem=1;
    printf("problem rmax with double negative rational with biggest on the right\n");
  }
  r3=rmax(r2,r1);
  if(r3.numerator!=r2.numerator ||r3.denominator!=r2.denominator){
    problem=1;
    printf("problem rmax with double negative rational with biggest on the left\n");
  }
  r3=rmax(r1,r1);
  if(r3.numerator!=r1.numerator ||r3.denominator!=r1.denominator){
    problem=1;
    printf("problem rmax with equals negative rational\n");
  }
  set_numerator(&r2,8);
  r3=rmax(r2,r2);
  if(r3.numerator!=r2.numerator ||r3.denominator!=r2.denominator){
    problem=1;
    printf("problem rmax with equals positive rational\n");
  }
  if(problem==1)
    printf("test rmax failed\n");
  else
    printf("test rmax passed\n");
  }

void test_rational(){
  test_get_denominator();
  test_set_denominator();
  test_get_numerator();
  test_set_numerator();
  test_simplify();
  test_gt();
  test_lt();
  test_gte();
  test_lte();
  test_eq();
  test_neq();
  test_radd();
  test_rsub();
  test_rmul();
  test_rdiv();
  test_rmin();
  test_rmax();
  struct Rational r;
  set_numerator(&r,1);
  set_denominator(&r,2);
  print_rational(r);
  printf("\n");
}






////////////////////////////////////////////////////////////////////////////
///////////////////////////////// TEST LIST /////////////////////////////////
/////////////////////////////////////////////////////////////////////////////


static struct list_node_t * new_list_node(void * data) {

	// TODO
	struct list_node_t * node = (struct list_node_t *)malloc(sizeof(struct list_node_t));
	node->data = data;
	node->predecessor = NULL;
	node->successor = NULL;
	return node;
}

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
	else printf("insert last passed\n");
}

void test_new_list_node() {
	int data = 4;
	void * test_data = &data;
	struct list_node_t * node  = new_list_node(&test_data);

	if(node == NULL) {
		printf("le neoud est null echec de teste de nouveau noeud \n");
	}
	if(node->data != &test_data) {
		printf("la data du noeud n'est pas correcte \n");
	}
	if (node->predecessor != NULL) {
		printf(" le predeceur n'est pas correcte\n");
	}
	if (node->successor != NULL) {
		printf("le successeur n'est pas correcte.\n");
	}else {
		printf("la creation d'un nouveau neoud marche \n");
	}
	// Free the allocated memory
	free(node);
}

void test_get_list_node_data() {

	int test_data = 4;
	struct list_node_t * node = new_list_node(&test_data);
	if(node == NULL) {
		printf("allocation de memoires echec\n");
	}
	int * retrieved_data = (int *)get_list_node_data(node);

	if (retrieved_data == &test_data && *retrieved_data == test_data) {
		printf("la data est bonne\n");
	} else {
		printf("data incorrecte.\n");
	}

	free(node);
}


void test_get_successor() {

	int value1 = 4;
	int value2 = 9;
	void * data1 = &value1;
	void * data2 = &value2;

	// Create two nodes to be used
	struct list_node_t * node1 = new_list_node(data1);
	struct list_node_t * node2 = new_list_node(data2);

	// check memory allocation
	if (node1 == NULL || node2 == NULL) {
		printf("Memory allocation failed for one of the nodes.\n");
		if (node1) free(node1);
		if (node2) free(node2);
		return;
	}

	// put the successor of node1 as node2
	set_successor(node1,node2);

	// Test: Successor du node1
	struct list_node_t * aux = get_successor(node1);
	if (aux->data == node2->data) {
		printf("Test passed: Successor of node1 correctly retrieved.\n");
	} else {
		printf("Test failed: Successor of node1 not correctly retrieved.\n");
	}

	// Test: No successor for node2 (last node)
	if (get_successor(node2) == NULL) {
		printf("Test passed: No successor for the last node.\n");
	} else {
		printf("Test failed: Successor should be NULL for the last node.\n");
	}

	// Test: No successor for a single-node list
	struct list_node_t * noeud_unique = new_list_node(data1);
	if (noeud_unique == NULL) {
		printf("Memory allocation failed for single-node test.\n");
	} else {
		if (get_successor(noeud_unique) == NULL) {
			printf("Test passed: No successor for a single-node list.\n");
		} else {
			printf("Test failed: Successor should be NULL for a single-node list.\n");
		}
		free(noeud_unique);
	}

	// Free allocated memory
	free(node1);
	free(node2);
}


void test_get_predecessor() {

		int value1 = 4;
		int value2 = 9;
		void * data1 = &value1;
		void * data2 = &value2;

		// Create a new list
		struct list_t * L = new_list();
		if (L == NULL) {
			printf("Memory allocation for new list failed\n");
			return;
		}

		// Insert data into the list
		list_insert_first(L, data1);
		list_insert_last(L, data2);

		// Retrieve the node pointers
		struct list_node_t * node1 = get_list_head(L);
		struct list_node_t * node2 = get_successor(node1);

		// Test: Get the predecessor of the second node
		struct list_node_t * pred2 = get_predecessor(node2);
		if (pred2 == NULL) {
			printf("Test failed: Predecessor of node2 is NULL but should be node1\n");
		} else if (pred2 == node1) {
			printf("Test passed: Predecessor of node2 correctly retrieved\n");
		} else {
			printf("Test failed: Incorrect predecessor retrieved for node2\n");
		}

		// Test: Get the predecessor of the first node
		pred2 = get_predecessor(node1);
		if (pred2 == NULL) {
			printf("Test passed: No predecessor for the first node\n");
		} else {
			printf("Test failed: Predecessor for the first node should be NULL\n");
		}

		// Clean up memory
		free(node1);
		free(node2);
		free(L);
	}


void test_set_list_node_data() {

	int value1 = 4;
	int value2 = 9;
	void * data1 = &value1;
	void * data2 = &value2;

	struct list_node_t * aux = new_list_node(data1);
	if (aux == NULL) {
		printf("Memory allocation failed in set list node data\n");
		return;
	}

	// cas de base
	set_list_node_data(aux, data2);

	if(aux->data != data2) {
		printf("set data est errone\n");
	}
	else {
		printf("Test set_list_node_data passed !\n");
	}

	free(aux);
}

void test_set_successor() {

	int value1 = 4;
	int value2 = 9;
	int value3 = 7;
	int value4 = 11;

	void * data1 = &value1;
	void * data2 = &value2;
	void * data3 = &value3;
	void * data4 = &value4;

	// cas noeud à sucesseur null  :
	struct list_node_t * aux1 = new_list_node(data1);
	set_successor(aux1, data2);

	if(aux1->successor == data2) printf("set successor Test Passed for no succ \n");
	else printf("Test set successor failed sur noeud a successeur null \n");


	// cas noeud à successeur non null

	struct list_node_t * node1 = new_list_node(data1);
	struct list_node_t * node2 = new_list_node(data2);
	struct list_node_t * node3 = new_list_node(data3);
	struct list_node_t * node4 = new_list_node(data4);

	set_successor(node1, node2);
	set_successor(node1, node3);
	if(node1->successor == node3) {
		printf("Test set successor with existing successor passed\n");
	} else {
		printf("Test set successor with existing successor failed\n");
	}

	// cas modification d'un noeud au milieu de la list

	node1->successor = node2;
	node2->successor = node3;

	set_successor(node1, node4 );

	if(node1->successor == node4 ) {
		printf("Set successor passed pour noeud au milieu \n");
	}
	else {
		printf("set successor echec quand le noeud est à change est au milieu de la liste \n");
	}

}
void test_set_predecessor() {

	int value1 = 4;
	int value2 = 9;
	int value3 = 7;


	void * data1 = &value1;
	void * data2 = &value2;
	void * data3 = &value3;

	struct list_node_t * node1 = new_list_node(data1);
	struct list_node_t * node2 = new_list_node(data2);
	struct list_node_t * node3 = new_list_node(data3);

	// cas noeud avec predecessor null


	set_predecessor(node1, node2);

	if(node1->predecessor == node2) {
		printf("set predecessor sur noeud a predecessor null passed\n");
	}
	else {
		printf("set predecessor sur noeud a predecessor null failed\n");
	}

	//cas noeud à predecesseur non null

	node1->predecessor = node2;

	set_predecessor(node1, node3);
	if(get_predecessor(node1) == node3) {
		printf("set predecessor sur noeud ayant déjà un prédecesseur passed \n");
	}
	else {
		printf("set predecessor sur noeud ayant déjà un prédecesseur failed \n");
	}
}

void test_new_list() {

	struct list_t * L = new_list();

	if(L->head != NULL) {
		printf("Test failed head not null\n");
	}
	if(L->tail != NULL) {
		printf("Test failed tail not null \n");
	}
	if(L->size != 0) {
		printf("Test failed size not zero \n");
	}else {
		printf("Test new list passed \n");
	}
	free(L);
}

void test_list_is_empty() {
	struct list_t * L = new_list();

	// cas list vide :
	if(list_is_empty(L) == 0) {
		printf(" Test failed : sur liste vide test list is empty");
	}
	// cas list non vide :

	int value1 = 4;
	void * data1 = &value1;
	list_insert_last(L, data1);
	if(list_is_empty(L) == 1) {
		printf(" Test failed : car la list n'est pas vide\n");
	}
	else {
		printf("Test passed list is empty !\n");
	}
	free(L);
}

void test_get_list_size() {
	struct list_t * L = new_list();

	int value1 = 4;
	int value2 = 9;

	void * data1 = &value1;
	void * data2 = &value2;

	if(get_list_size(L) != 0) {
		printf("get list size failed\n");
	}

	list_insert_last(L, data1);
	list_insert_last(L, data2);

	if(get_list_size(L) != 2) {
		printf("get list size failed \n");
	}
	else
		printf("Get list size passed !\n");
	free(L);

}

void test_get_list_head() {
	struct list_t * L = new_list();

	// cas de liste vide

	if( get_list_head(L) == NULL ) {
		printf("Test passed: pour liste vide get list head \n");
	}

	int value1 = 4;
	int value2 = 9;

	void * data1 = &value1;
	void * data2 = &value2;

	list_insert_last(L, data1); list_insert_last(L, data2);

	// cas liste peuple de noeud..

	if(get_list_node_data(get_list_head(L)) == data1) {
		printf("Test passed pour list peuplee get head \n");
	}
	else {
		printf("Test failed ! get list head \n");
	}
	free(L);
}

void test_get_list_tail() {
	struct list_t * L = new_list();

	// cas de liste vide

	if( get_list_tail(L) == NULL ) {
		printf("Test passed : get list tail \n");
	}

	int value1 = 4;
	int value2 = 9;

	void * data1 = &value1;
	void * data2 = &value2;

	list_insert_last(L, data1);

	// cas liste 1 element

	if(get_list_node_data(get_list_tail(L)) == data1) {
		printf("Test passed: liste 1 elmt - get list tail\n");
	}
	else {
		printf("Test failed:  liste 1 elmt - get list tail \n");
	}

	list_insert_last(L, data2);

	// cas list element multiple

	struct list_node_t * tail = get_list_tail(L);
	if (tail != NULL && get_list_node_data(tail) == data2) {
		printf("Test passed: get_list_tail() correctly returned the last node in a multi-element list.\n");
	} else {
		printf("Test failed: get_list_tail() did not return the correct tail for a multi-element list.\n");
	}

	free(L);
}

void test_increase_list_size() {
	struct list_t * L = new_list();
	increase_list_size(L); increase_list_size(L);
	if(get_list_size(L) == 2) {
		printf("Test passed : increase_list_size\n");
	}
	else {
		printf("Test failed : increase list size \n");
	}
}

void test_decrease_list_size() {
	struct list_t * L = new_list();

	// cas list vide ::
	decrease_list_size(L);
	if(get_list_size(L) == 0) {
		printf("Test passed with zero element doesn't decrease: decrease_list_size\n");
	}
	// cas list non vide ::
	int value1 = 4;
	void * data1 = &value1;
	int value2 = 9;
	void * data2 = &value2;

	list_insert_last(L, data1);
	list_insert_last(L, data2);

	decrease_list_size(L);
	if(get_list_size(L) == 1) {
		printf("Test passed : decrease_list_size\n");
	}
	else {
		printf("Test failed : decrease list size \n");
	}
	free(L);
}

void test_set_list_size() {
	struct list_t * L = new_list();
	unsigned int size1 = 8;


	// cas taille +ve
	set_list_size(L, size1);

	if(get_list_size(L) == 8) {
		printf("Test passed : postive size set list size \n");
	}
	else {
		printf("Test failed : positive size set list size \n");
	}
	free(L);

}

void test_set_list_head() {

	struct list_t * L = new_list();

	// cas list vide :::
	int value1 = 4;
	int value2 = 9;


	void * data1 = &value1;
	void * data2 = &value2;

	struct list_node_t * node1 = new_list_node(data1);

	set_list_head(L, node1);

	if(get_list_node_data(get_list_head(L)) == data1) {
		printf("Test passed : for list vide set list head \n");
	}

	// cas list a un element
	struct list_node_t * node2 = new_list_node(data2);

	set_list_head(L, node2);
	if(get_list_node_data(get_list_head(L)) == data2) {
		printf("Test passed : for list with one element set list head \n");
	}

free(L);
}

void test_set_list_tail() {

	struct list_t * L = new_list();

	// cas list vide :::
	int value1 = 4;
	int value2 = 9;


	void * data1 = &value1;
	void * data2 = &value2;

	struct list_node_t * node1 = new_list_node(data1);

	set_list_tail(L, node1);

	if(get_list_node_data(get_list_tail(L)) == data1) {
		printf("Test passed : for list vide - set list tail \n");
	}

	// cas list a un element
	struct list_node_t * node2 = new_list_node(data2);

	set_list_tail(L, node2);
	if(get_list_node_data(get_list_tail(L)) == data2) {
		printf("Test passed : for list with one element - set list tail \n");
	}
	else {
		printf("Test failed: for test - set list tail");
	}


}

// i don't know what to put at the place of free data yet so i will comment the entire TEST !!

void test_delete_list() {
	struct list_t *L = new_list();

	delete_list(L, freeInt);

	// cas list vide
	if (get_list_size(L) == 0 && get_list_head(L) == NULL && get_list_tail(L) == NULL) {
		printf("Test passed: delete_list sur liste vide.\n");
	} else {
		printf("Test failed: delete_list sur liste vide.\n");
	}

	// cas list a un noeud
	int value = 42;
	void *data = malloc(sizeof(int));
	*(int *)data = value;

	list_insert_last(L, data);

	delete_list(L, freeInt);


	if (get_list_size(L) == 0 && get_list_head(L) == NULL && get_list_tail(L) == NULL) {
		printf("Test passed: delete_list pour list a un noeud.\n");
	} else {
		printf("Test failed: delete_list  pour list a un noeud.\n");
	}

	// cas list à noeud multiple
	int value1 = 42, value2 = 99;
	void * data1 = malloc(sizeof(int));
	void * data2 = malloc(sizeof(int));
	*(int *)data1 = value1;
	*(int *)data2 = value2;

	list_insert_last(L, data1);
	list_insert_last(L, data2);

	delete_list(L, freeInt);

	if (get_list_size(L) == 0 && get_list_head(L) == NULL && get_list_tail(L) == NULL) {
		printf("Test passed: delete_list on multiple nodes.\n");
	} else {
		printf("Test failed: delete_list on multiple nodes.\n");
	}


}


// je manque d'information sur la fonction viewData du coup je ne peux pas l'utiliser

void test_view_list() {
	// cas liste vide
	struct list_t * L = new_list();
	printf("Cas d'une liste vide :");
	view_list(L, viewInt);
	printf("\n");

	// cas un noeud
	int value1 = 4;
	void *data1 = malloc(sizeof(int));
	*(int *)data1 = value1;
	list_insert_last(L, data1);
	printf("cas d'une liste à 1 element :\n");
	view_list(L, viewInt);
	printf("\n");

	// cas noeud multiple
	int value2 = 13;
	void *data2 = malloc(sizeof(int));
	*(int *)data2 = value2;
	list_insert_last(L, data2);
	printf("cas liste a noeud multiple :\n");
	view_list(L, viewInt);
	printf("\n");

	free(data1);
	free(data2);
	free(L);
}


void test_list_insert_first() {
	struct list_t *L = new_list();

	int value1 = 11, value2 = 22, value3 = 33;
	void *data1 = &value1, *data2 = &value2, *data3 = &value3;

	// Cas: Insérer dans une liste vide
	list_insert_first(L, data1);
	if (get_list_size(L) == 1 && get_list_node_data(get_list_head(L)) != data1) {
		printf("Test failed: Insertion dans une liste vide\n");
	}

	// Cas: Ajouter un deuxième élément en tête
	list_insert_first(L, data2);
	if (get_list_size(L) == 2 && get_list_node_data(get_list_head(L)) != data2) {
		printf("Test failed: Insertion d'un deuxième élément\n");
	}

	// Cas: Ajouter un troisième élément en tête
	list_insert_first(L, data3);
	if (get_list_size(L) == 3 && get_list_node_data(get_list_head(L)) != data3) {
			printf("Test failed: Insertion d'un troisième élément\n");
		}

		// Vérification finale: Parcourir la liste pour valider l'ordre
		struct list_node_t * current = get_list_head(L);
		if (get_list_node_data(current) == data3 &&
			get_list_node_data(get_successor(current)) == data2 &&
			get_list_node_data(get_successor(get_successor(current))) == data1) {
			printf("Test passed: Ordre des éléments correct - test list insert first\n");
			} else {
				printf("Test failed: Ordre des éléments incorrect - test list insert first\n");
			}

		free(L);
}

void test_list_insert_after() {
    struct list_t * L = new_list();
    int value1 = 11, value2 = 22, value3 = 33;
    void *data1 = &value1, *data2 = &value2, *data3 = &value3;

    // Cas: Insertion après un nœud dans une liste peuplée
    list_insert_first(L, data1);
    struct list_node_t * head = get_list_head(L);
    list_insert_after(L, data2, head);

    if (!(get_list_size(L) == 2 && get_list_node_data(get_successor(head)) == data2)) {
        printf("Test failed: Insertion après le premier élément\n");
    }

    // Cas: Insertion au milieu
    struct list_node_t * secondNode = get_successor(head);
    list_insert_after(L, data3, secondNode);

    if (!(get_list_size(L) == 3 &&
        get_list_node_data(get_successor(secondNode)) == data3)) {
        printf("Test failed: Insertion au milieu\n");
    }

    // Vérification finale de l'ordre des éléments
    struct list_node_t * current = get_list_head(L);
    if (get_list_node_data(current) == data1 &&
        get_list_node_data(get_successor(current)) == data2 &&
        get_list_node_data(get_successor(get_successor(current))) == data3) {
        printf("Test passed: Ordre correct - test_list_insert_after \n");
    } else {
        printf("Test failed: Ordre incorrect - test_list_insert_after \n");
    }
    free(L);
}

void test_list_remove_first() {
	struct list_t * L = new_list();

	// Test 2 : Liste avec un seul élément
	int value1 = 3;
	list_insert_first(L, &value1);
	void * data = list_remove_first(L);
	if (!(data == &value1 && get_list_head(L) == NULL && get_list_size(L) == 0)) {
		printf("Test failed: Suppression sur une liste avec un seul élément\n");
	}

	// Test 3 : Liste avec plusieurs éléments
	int value2 = 11, value3 = 22;
	list_insert_first(L, &value2);
	list_insert_first(L, &value3);
	data = list_remove_first(L);
	if (!(data == &value3 && get_list_node_data(get_list_head(L)) == &value2 && get_list_size(L) == 1)) {
		printf("Test failed: Suppression sur une liste avec plusieurs éléments\n");
	}
	else {
		printf("Test passed : test_list_remove_first \n");
	}

	free(L);
}

void test_list_remove_last() {
	struct list_t * L = new_list();

	// cas 2 : Liste avec un seul élément
	int value1 = 42;
	list_insert_last(L, &value1);
	void * data = list_remove_last(L);
	if (!(data == &value1 && get_list_head(L) == NULL && get_list_tail(L) == NULL && get_list_size(L) == 0)) {
		printf("Test failed: Suppression sur une liste avec un seul élément\n");
	}

	// cas 3 : Liste avec plusieurs éléments
	int value2 = 11, value3 = 22;
	list_insert_last(L, &value2);
	list_insert_last(L, &value3);
	data = list_remove_last(L);
	if (!(data == &value3 && get_list_node_data(get_list_tail(L)) == &value2 && get_list_size(L) == 1)) {
		printf("Test failed: Suppression sur une liste avec plusieurs éléments\n");
	}

	// cas 4 : Vérification des pointeurs après suppression du dernier élément
	data = list_remove_last(L);
	if (data == &value2 && get_list_head(L) == NULL && get_list_tail(L) == NULL && get_list_size(L) == 0) {
		printf("Test passed: - test list remove last\n");
	} else {
		printf("Test failed: Suppression du dernier élément\n");
	}

	free(L);
}

void test_list_remove_node() {
	struct list_t * L = new_list();

	int value1 = 10, value2 = 20, value3 = 30;
	void *data1 = &value1, *data2 = &value2, *data3 = &value3;

	// Ajouter des éléments dans la liste
	struct list_node_t *node1 = new_list_node(data1);
	struct list_node_t *node2 = new_list_node(data2);
	struct list_node_t *node3 = new_list_node(data3);

	set_list_head(L, node1);
	set_list_tail(L, node3);
	set_successor(node1, node2);
	set_successor(node2, node3);
	set_predecessor(node2, node1);
	set_predecessor(node3, node2);
	set_list_size(L, 3);

	// Cas 1 : Supprimer le nœud tête
	void * removedData = list_remove_node(L, node1);
	if (!(removedData == data1 && get_list_head(L) == node2 && get_list_size(L) == 2)) {
		printf("Test failed: Remove head node\n");
	}

	// Cas 2 : Supprimer le nœud queue
	removedData = list_remove_node(L, node3);
	if (!(removedData == data3 && get_list_tail(L) == node2 && get_list_size(L) == 1)) {
		printf("Test failed: Remove tail node\n");
	}

	// Cas 3 : Supprimer un nœud intermédiaire
	list_insert_last(L, data3);
	removedData = list_remove_node(L, node2);
	if (!(removedData == data2 && get_list_head(L) == get_list_tail(L) && get_list_size(L) == 1)) {
		printf("Test failed: Remove intermediate node\n");
	}

	// Cas 4 : Liste vide après suppression
	list_remove_node(L, get_list_head(L));
	if (get_list_size(L) == 0 && get_list_head(L) == NULL && get_list_tail(L) == NULL) {
		printf("Test passed: - test list remove node\n");
	} else {
		printf("Test failed: List empty after removing all nodes\n");
	}

	free(L);
}

void test_list_find_node() {
	struct list_t * L = new_list();

	int value1 = 10, value2 = 20, value3 = 30;
	void *data1 = &value1, *data2 = &value2, *data3 = &value3;

	struct list_node_t * node1 = new_list_node(data1);
	struct list_node_t * node2 = new_list_node(data2);
	struct list_node_t * node3 = new_list_node(data3);

	set_list_head(L, node1);
	set_list_tail(L, node3);
	set_successor(node1, node2);
	set_successor(node2, node3);
	set_predecessor(node2, node1);
	set_predecessor(node3, node2);
	set_list_size(L, 3);

	// Test pour un élément présent
	struct list_node_t * found = list_find_node(L, data2);
	if (found == node2) {
		printf("Test passed: Node found in the list\n");
	} else {
		printf("Test failed: Node not found in the list\n");
	}

	// Test pour un élément absent
	int value4 = 40;
	void *data4 = &value4;
	found = list_find_node(L, data4);
	if (found == NULL) {
		printf("Test passed: Node not found for absent data\n");
	} else {
		printf("Test failed: Unexpected node found\n");
	}

	free(L);
}

void test_list_swap_nodes_data() {
	int value1 = 42, value2 = 99;
	void * data1 = &value1, * data2 = &value2;

	struct list_node_t * node1 = new_list_node(data1);
	struct list_node_t * node2 = new_list_node(data2);

	// Vérification avant l'échange
	printf("Before swap: Node1 = %d, Node2 = %d\n", *(int *)get_list_node_data(node1), *(int *)get_list_node_data(node2));

	list_swap_nodes_data(node1, node2);

	// Vérification après l'échange
	printf("After swap: Node1 = %d, Node2 = %d\n", *(int *)get_list_node_data(node1), *(int *)get_list_node_data(node2));

	// Vérification des résultats
	if (*(int *)get_list_node_data(node1) == 99 && *(int *)get_list_node_data(node2) == 42) {
		printf("Test passed: list_swap_nodes_data\n");
	} else {
		printf("Test failed: list_swap_nodes_data\n");
	}

	free(node1);
	free(node2);
}


int test_list() {
	printf("-------------------------\n");
	printf("-------------------------\n");
	printf(" ***DEBUT TEST LIST*** \n");
	printf("-------------------------\n");
	printf("-------------------------\n");
	test_new_list_node();
	printf("-------------------------\n");
	test_list_insert_last();
	printf("-------------------------\n");
	test_get_list_node_data();
	printf("-------------------------\n");
	test_get_successor();
	printf("-------------------------\n");
	test_get_predecessor();
	printf("-------------------------\n");
	test_set_list_node_data();
	printf("-------------------------\n");
	test_set_successor();
	printf("-------------------------\n");
	test_set_predecessor();
	printf("-------------------------\n");
	test_new_list();
	printf("-------------------------\n");
	test_list_is_empty();
	printf("-------------------------\n");
	test_get_list_size();
	printf("-------------------------\n");
	test_get_list_head();
	printf("-------------------------\n");
	test_get_list_tail();
	printf("-------------------------\n");
	test_increase_list_size();
	printf("-------------------------\n");
	test_decrease_list_size();
	printf("-------------------------\n");
	test_set_list_size();
	printf("-------------------------\n");
	test_set_list_head();
	printf("-------------------------\n");
	test_set_list_tail();
	printf("-------------------------\n");
	test_delete_list();
	printf("-------------------------\n");
	test_view_list();
	printf("-------------------------\n");
	test_list_insert_first();
	printf("-------------------------\n");
	test_list_insert_after();
	printf("-------------------------\n");
	test_list_remove_first();
	printf("-------------------------\n");
	test_list_remove_last();
	printf("-------------------------\n");
	test_list_remove_node();
	printf("-------------------------\n");
	test_list_find_node();
	printf("-------------------------\n");
	test_list_swap_nodes_data();
	printf("-------------------------\n");
	printf("***FIN DE TEST LIST*** \n");
	printf("-------------------------\n");
	printf("-------------------------\n");

	return 0;
}

///////////////////////////////////////////////////////////////////////
//////////////////////////////// LIST FIN /////////////////////////////////
///////////////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////////////////////
/////////////////////////////// TEST GEOMETRY ///////////////////////////////
/////////////////////////////////////////////////////////////////////////////
	void test_new_point(){
 	struct Point *p;
    struct Rational x,y;
    int problem=0;
    set_numerator(&x,1);
    set_numerator(&y,2);
    set_denominator(&x,1);
    set_denominator(&y,1);
    p=new_point(x,y);
    if(neq(p->x,x)){
      problem=1;
      printf("problem with x while creating new point\n");
      }
    if(neq(p->y,y)){
      problem=1;
      printf("problem with y while creating new point\n");
      }
    p=new_point(y,x);
    if(neq(p->x,y)){
      problem=1;
      printf("problem with x while creating a new point over an old one\n");
      }
    if(neq(p->y,x)){
      problem=1;
      printf("problem with y while creating new point over an old one\n");
      }
    if(problem==1)
      printf("test new point failed\n");
    else
      printf("test new point passed\n");
}
void test_getter_geometry_point(){
  	struct Point *p;
	struct Rational x,y;
	int problem=0;
	set_numerator(&x,1);
	set_numerator(&y,2);
	set_denominator(&x,1);
	set_denominator(&y,1);
	p=new_point(x,y);
    if(neq(get_x(p),x)){
      problem=1;
      printf("problem get_x\n");
      }
    if(neq(get_y(p),y)){
      problem=1;
      printf("problem get_y\n");
     }
    if(problem==1)
      printf("test getter failed\n");
    else
      printf("test getter passed\n");
}

void test_setter_geometry_point(){
  	struct Point *p;
	struct Rational x,y;
	int problem=0;
	set_numerator(&x,1);
	set_numerator(&y,2);
	set_denominator(&x,1);
	set_denominator(&y,1);
	p=new_point(x,y);
    set_x(p,y);
    set_y(p,x);
    if(neq(get_x(p),y)){
      problem=1;
      printf("problem set_x\n");
      }
    if(neq(get_y(p),x)){
      problem=1;
      printf("problem set_y\n");
     }
    if(problem==1)
      printf("test setter failed\n");
    else
      printf("test setter passed\n");
}

void test_new_segment(){
  	struct Point *p1,*p2;
	struct Rational x,y;
    struct Segment *s;
	int problem=0;
	set_numerator(&x,1);
	set_numerator(&y,2);
	set_denominator(&x,1);
	set_denominator(&y,1);
	p1=new_point(x,y);
    p2=new_point(y,x);
    s=new_segment(p1,p2);
    if(neq(s->endpoint1->x,x)||neq(s->endpoint1->y,y)){
      problem=1;
      printf("problem with endpoint1 while creating new segment\n");
    }
    if (neq(s->endpoint2->x,y)||neq(s->endpoint2->y,x)){
      problem=1;
      printf("problem with endpoint2 while creating new segment\n");
    }
    s=new_segment(p2,p1);
    if(neq(s->endpoint1->x,y)||neq(s->endpoint1->y,x)){
      problem=1;
      printf("problem with endpoint1 while creating new segment over an old one\n");
    }
    if (neq(s->endpoint2->x,x)||neq(s->endpoint2->y,y)){
      problem=1;
      printf("problem with endpoint2 while creating new segment over an old one\n");
    }
    if(problem==1)
      printf("test new_segment failed\n");
    else
      printf("test new_segment passed\n");
	free_segment(s);
}



void test_getter_geometry_segment()
{
	struct Point *p1,*p2;
	struct Rational x,y;
	struct Segment *s;
	int problem=0;
	set_numerator(&x,1);
	set_numerator(&y,2);
	set_denominator(&x,1);
	set_denominator(&y,1);
	p1=new_point(x,y);
	p2=new_point(y,x);
	s=new_segment(p1,p2);
	if (get_endpoint1(s)!=p1)
	{
		problem=1;
		printf("Problem getting endpoint1\n");
	}
	if (get_endpoint2(s)!=p2)
	{
		problem=1;
		printf("Problem getting endpoint2\n");
	}
	if (problem==1)
		printf("test getter endpoint failed\n");
	else
		printf("test getter endpoint passed\n");
	free_segment(s);
}

void test_setter_geometry_segment()
{
	struct Point *p1,*p2;
	struct Rational x,y;
	struct Segment *s;
	int problem=0;
	set_numerator(&x,1);
	set_numerator(&y,2);
	set_denominator(&x,1);
	set_denominator(&y,1);
	p1=new_point(x,y);
	p2=new_point(y,x);
	s=new_segment(p1,p2);
	set_endpoint1(s,p2);
	if(p2!=get_endpoint1(s))
	{
		problem=1;
		printf("problem set endpoint1\n");
	}
	set_endpoint2(s,p1);
	if(p1!=get_endpoint2(s))
	{
		problem=1;
		printf("problem set endpoint2\n");
	}
	if(problem==1)
		printf("test setting endpoints failed\n");
	else
		printf("test setting endpoint passed\n");
	free_segment(s);
}

void test_point_precedes()
{
	struct Point *p1,*p2;
	struct Rational x,y;
	int problem=0;
	set_numerator(&x,1);
	set_numerator(&y,2);
	set_denominator(&x,1);
	set_denominator(&y,1);
	p1=new_point(x,y);
	p2=new_point(y,x);
	if(point_precedes(p1,p1)!=0)
	{
		problem=1;
		printf("problem point precedes with a point that have the same values\n");
	}
	if(point_precedes(p1,p2)!=1)
	{
		problem=1;
		printf("problem point precedes with the first point on the left\n");
	}
	if(point_precedes(p2,p1)!=0)
	{
		problem=1;
		printf("problem point precedes with the first point on the right\n");
	}
	p2=new_point(x,x);
	if(point_precedes(p1,p2)!=1)
	{
		problem=1;
		printf("problem point precedes with same x and the one with biggest y on the left\n");
	}
	if(point_precedes(p2,p1)!=0)
	{
		problem=1;
		printf("problem point precedes with same x and the one with biggest y on the right\n");
	}
	set_numerator(&x,-1);
	p1=new_point(x,y);
	if(point_precedes(p1,p2)!=1)
	{
		problem=1;
		printf("problem point precedes with negative x on the left\n");
	}
	if(point_precedes(p2,p1)!=0)
	{
		problem=1;
		printf("problem point precedes with negative x on the right\n");
	}
	set_numerator(&x,-2);
	p2=new_point(x,y);
	if(point_precedes(p1,p2)!=0)
	{
		problem=1;
		printf("problem point precedes with double negative x with the smallest on the right\n");
	}
	if(point_precedes(p2,p1)!=1)
	{
		problem=1;
		printf("problem point precedes with double negative x with the smallest on the left\n");
	}
	if (problem==1)
		printf("test point precedes failed\n");
	else
		printf("test point precedes passed\n");
}

void test_segment_precedes()
{
	struct Point *p1,*p2,*p3,*p4;
	struct Rational x0,x1,y1,x2,y2;
	struct Segment *s1,*s2;
	int problem=0;
	set_numerator(&x1,1);
	set_numerator(&y1,2);
	set_denominator(&x1,1);
	set_denominator(&y1,1);
	set_numerator(&x2,3);
	set_numerator(&y2,1);
	set_denominator(&x2,1);
	set_denominator(&y2,1);
	set_numerator(&x0,2);
	set_denominator(&x0,1);
	p1=new_point(x1,y1);
	p2=new_point(x2,y1);
	p3=new_point(x1,y2);
	p4=new_point(x2,y2);
	s1=new_segment(p1,p2);
	s2=new_segment(p3,p4);
	if(segment_precedes(s1,s2,x0) !=1 )
	{
		problem=1;
		printf("problem when s1 is always over s2 and s1 is used on the left in segment_precedes\n");
	}
	if(segment_precedes(s2,s1,x0)!=0)
	{
		problem=1;
		printf("problem when s1 is always over s2 and s1 is used on the right in segment_precedes\n");
	}
	s1=new_segment(p1,p4);
	s2=new_segment(p3,p2);
	if(segment_precedes(s1,s2,x0)!=0)
	{
		problem=1;
		printf("problem when x0 is on the intersection point and s1 goes under s2 just after with s1 on the left in segment_precedes\n");
	}
	if(segment_precedes(s2,s1,x0)!=1)
	{
		problem=1;
		printf("problem when x0 is on the intersection point and s1 goes under s2 just after with s1 on the right in segment_precedes\n");
	}
	if (problem==1)
		printf("test segment precedes failed\n");
	else
		printf("test segment precedes passed\n");
	free_segment(s1); free_segment(s2);
}

void test_geometry(){
  	test_new_point();
  	test_getter_geometry_point();
  	test_setter_geometry_point();
  	struct Point *p1,*p2;
  	struct Rational x,y;
	struct Segment *s;
	set_numerator(&x,1);
	set_numerator(&y,2);
	set_denominator(&x,1);
	set_denominator(&y,1);
	p1=new_point(x,y);
    print_point(p1);
    test_new_segment();
	test_getter_geometry_segment();
	test_setter_geometry_segment();
	p2=new_point(y,x);
	s=new_segment(p1,p2);
	print_segment(s);
	test_point_precedes();
	test_segment_precedes();
	free_segment(s);
}
///////////////////////////////////////////////////////////////////////
//////////////////////////////// TEST ALGO /////////////////////
///////////////////////////////////////////////////////////////////////
void test_load_segment() {
	struct list_t * L = load_segments("data/input");
	view_list(L, print_segment);
}


struct list_t * test_all_pairs() {
	/*struct Rational a_x; set_denominator(&a_x, 1); set_numerator(&a_x, 0);
    struct Rational a_y; set_numerator(&a_y, 4); set_denominator(&a_y, 1);
    struct Rational b_x; set_denominator(&b_x, 1); set_numerator(&b_x, 12);
    struct Rational b_y; set_numerator(&b_y, 2); set_denominator(&b_y, 1);
    struct Rational c_x; set_denominator(&c_x, 1); set_numerator(&c_x, 10);
    struct Rational c_y; set_numerator(&c_y, 8); set_denominator(&c_y, 1);
    struct Rational d_x; set_denominator(&d_x, 1); set_numerator(&d_x, 4);
    struct Rational d_y; set_numerator(&d_y, 2); set_denominator(&d_y, 1);
    struct Point * p1 = new_point(a_x, a_y);
    struct Point * p2 = new_point(b_x, b_y);
    struct Point * p3 = new_point(c_x, c_y);
    struct Point * p4 = new_point(d_x, d_y);
    struct Segment * s1 = new_segment(p1, p2);
    struct Segment * s2 = new_segment(p3, p4);
    struct list_t * list = new_list();

    list_insert_first(list, s1);
    list_insert_last(list, s2);*/
	struct list_t * list = load_segments("data/input");
    struct list_t * intersection = all_pairs(list);
    view_list(intersection,print_point);
	return intersection;
	////////////////////////////////////////////////

}
void test_save_intersection() {

	struct list_t * aux = test_all_pairs();
	save_intersections("Houda", aux);
}

void test_BentleyOttmann() {
    printf("Début des tests de Bentley-Ottmann...\n");

    // Cas 1: Aucun segment (liste vide)
    struct list_t * empty_segments = new_list();
    struct list_t * empty_intersections = BentleyOttmann(empty_segments);
    assert(list_is_empty(empty_intersections) == 1);
    printf("Test 1 (aucun segment): PASS \n");

    // Cas 2: Segments sans intersections
	// Create rational numbers for segment 1 endpoints
	struct Rational *x1 = malloc(sizeof(struct Rational));
	struct Rational *y1 = malloc(sizeof(struct Rational));
	struct Rational *x2 = malloc(sizeof(struct Rational));
	struct Rational *y2 = malloc(sizeof(struct Rational));
	struct Rational *x3 = malloc(sizeof(struct Rational));
	struct Rational *y3 = malloc(sizeof(struct Rational));
	struct Rational *x4 = malloc(sizeof(struct Rational));
	struct Rational *y4 = malloc(sizeof(struct Rational));

	set_numerator(x1, 0); set_denominator(x1, 1);
	set_numerator(y1, 0); set_denominator(y1, 1);
	set_numerator(x2, 1); set_denominator(x2, 1);
	set_numerator(y2, 1); set_denominator(y2, 1);

	// Create rational numbers for segment 2 endpoints
	set_numerator(x3, 2); set_denominator(x3, 1);
	set_numerator(y3, 2); set_denominator(y3, 1);
	set_numerator(x4, 3); set_denominator(x4, 1);
	set_numerator(y4, 3); set_denominator(y4, 1);

	// Create non-intersecting segments
	struct list_t *non_intersecting_segments = new_list();
	struct Segment *seg1 = new_segment(new_point(*x1, *y1), new_point(*x2, *y2));
	struct Segment *seg2 = new_segment(new_point(*x3, *y3), new_point(*x4, *y4));
	list_insert_last(non_intersecting_segments, &seg1);
	list_insert_last(non_intersecting_segments, &seg2);


	// Run Bentley-Ottmann algorithm
	struct list_t * intersections = BentleyOttmann(non_intersecting_segments);

	// Validate that no intersections are detected
	assert(list_is_empty(intersections) == 1);

	// Output for debugging (optional)
	if (list_is_empty(intersections) == 1) {
		printf("Test passed: No intersections detected.\n");
	} else {
		printf("Test failed: Unexpected intersections detected.\n");
	}

	// Cleanup memory
	delete_list(non_intersecting_segments, free_segment);
	delete_list(intersections, free);
	free(x1); free(y1); free(x2); free(y2);
	free(x3); free(y3); free(x4); free(y4);

    // Cas 3: Segments avec une intersection
	// create rational numbers for segment 3 endpoints
	struct Rational *x5 = malloc(sizeof(struct Rational));
	struct Rational *y5 = malloc(sizeof(struct Rational));
	struct Rational *x6 = malloc(sizeof(struct Rational));
	struct Rational *y6 = malloc(sizeof(struct Rational));

	set_numerator(x5, 0); set_denominator(x5, 1);
	set_numerator(y5, 0); set_denominator(y5, 1);
	set_numerator(x6, 2); set_denominator(x6, 1);
	set_numerator(y6, 2); set_denominator(y6, 1);

	// Create rational numbers for segment 4 endpoints
	struct Rational *x7 = malloc(sizeof(struct Rational));
	struct Rational *y7 = malloc(sizeof(struct Rational));
	struct Rational *x8 = malloc(sizeof(struct Rational));
	struct Rational *y8 = malloc(sizeof(struct Rational));

	set_numerator(x7, 0); set_denominator(x7, 1);
	set_numerator(y7, 2); set_denominator(y7, 1);
	set_numerator(x8, 2); set_denominator(x8, 1);
	set_numerator(y8, 0); set_denominator(y8, 1);

    struct list_t * intersecting_segments = new_list();
	struct Segment *seg3 = new_segment(new_point(*x5, *y5), new_point(*x6, *y6));
	struct Segment *seg4 = new_segment(new_point(*x7, *y7), new_point(*x8, *y8));
    list_insert_last(intersecting_segments, seg3);
    list_insert_last(intersecting_segments, seg4);

   intersections = BentleyOttmann(intersecting_segments);

    // Vérifier l'intersection
    assert(get_list_size(intersections) == 1);
	assert(list_is_empty(intersections) != 1);
    printf("Test 3 (segments avec une intersection): PASS\n");

	// clean up memory
	delete_list(intersecting_segments, free_segment);
	delete_list(intersections, free);
	free(x5); free(y5); free(x6); free(y6);
	free(x7); free(y7); free(x8); free(y8);

    // Cas 4: Plusieurs intersections


	// Create rational numbers for segment 5 endpoints
	struct Rational *x9 = malloc(sizeof(struct Rational));
	struct Rational *y9 = malloc(sizeof(struct Rational));
	struct Rational *x10 = malloc(sizeof(struct Rational));
	struct Rational *y10 = malloc(sizeof(struct Rational));

	set_numerator(x9, 0); set_denominator(x9, 1);
	set_numerator(y9, 0); set_denominator(y9, 1);
	set_numerator(x10, 4); set_denominator(x10, 1);
	set_numerator(y10, 4); set_denominator(y10, 1);

	// Create rational numbers for segment 6 endpoints
	struct Rational *x11 = malloc(sizeof(struct Rational));
	struct Rational *y11 = malloc(sizeof(struct Rational));
	struct Rational *x12 = malloc(sizeof(struct Rational));
	struct Rational *y12 = malloc(sizeof(struct Rational));

	set_numerator(x11, 0); set_denominator(x11, 1);
	set_numerator(y11, 4); set_denominator(y11, 1);
	set_numerator(x12, 4); set_denominator(x12, 1);
	set_numerator(y12, 0); set_denominator(y12, 1);

	// Create rational numbers for segment 7 endpoints
	struct Rational *x13 = malloc(sizeof(struct Rational));
	struct Rational *y13 = malloc(sizeof(struct Rational));
	struct Rational *x14 = malloc(sizeof(struct Rational));
	struct Rational *y14 = malloc(sizeof(struct Rational));

	set_numerator(x13, 2); set_denominator(x13, 1);
	set_numerator(y13, 0); set_denominator(y13, 1);
	set_numerator(x14, 2); set_denominator(x14, 1);
	set_numerator(y14, 4); set_denominator(y14, 1);

	// create multiple intersecting segments

	struct list_t *multiple_intersecting_segments = new_list();
	struct Segment *seg5 = new_segment(new_point(*x9, *y9), new_point(*x10, *y10));
	struct Segment *seg6 = new_segment(new_point(*x11, *y11), new_point(*x12, *y12));
	struct Segment *seg7 = new_segment(new_point(*x13, *y13), new_point(*x14, *y14));
    list_insert_last(multiple_intersecting_segments, seg5);
    list_insert_last(multiple_intersecting_segments, seg6);
    list_insert_last(multiple_intersecting_segments, seg7);

    struct list_t * multiple_intersections = BentleyOttmann(multiple_intersecting_segments);

    // Vérifier les intersections
	assert(list_is_empty(multiple_intersections) !=1);
	assert(get_list_size(multiple_intersections) >= 3);

	if (list_is_empty(multiple_intersections) != 1) {
		printf("Test passed: Multiple intersections detected.\n");
	} else {
		printf("Test failed: No intersections detected.\n");
	}

	// Cleanup memory
	delete_list(multiple_intersecting_segments, free_segment);
	delete_list(multiple_intersections, free);
	free(x9); free(y9); free(x10); free(y10);
	free(x11); free(y11); free(x12); free(y12);
	free(x13); free(y13); free(x14); free(y14);


    // Cas 5: Segments superposés (cas limite)
	// Create rational numbers for segment 8 endpoints
	struct Rational *x15 = malloc(sizeof(struct Rational));
	struct Rational *y15 = malloc(sizeof(struct Rational));
	struct Rational *x16 = malloc(sizeof(struct Rational));
	struct Rational *y16 = malloc(sizeof(struct Rational));

	set_numerator(x15, 0); set_denominator(x15, 1);
	set_numerator(y15, 0); set_denominator(y15, 1);
	set_numerator(x16, 4); set_denominator(x16, 1);
	set_numerator(y16, 4); set_denominator(y16, 1);

	// Create rational numbers for segment 9 endpoints
	struct Rational *x17 = malloc(sizeof(struct Rational));
	struct Rational *y17 = malloc(sizeof(struct Rational));
	struct Rational *x18 = malloc(sizeof(struct Rational));
	struct Rational *y18 = malloc(sizeof(struct Rational));

	set_numerator(x17, 2); set_denominator(x17, 1);
	set_numerator(y17, 2); set_denominator(y17, 1);
	set_numerator(x18, 6); set_denominator(x18, 1);
	set_numerator(y18, 6); set_denominator(y18, 1);

	// Create overlapping segments
	struct list_t *overlapping_segments = new_list();
	struct Segment *seg8 = new_segment(new_point(*x15, *y15), new_point(*x16, *y16));
	struct Segment *seg9 = new_segment(new_point(*x17, *y17), new_point(*x18, *y18));
	list_insert_last(overlapping_segments, seg8);
	list_insert_last(overlapping_segments, seg9);

	// Run Bentley-Ottmann algorithm
	struct list_t *overlapping_intersections = BentleyOttmann(overlapping_segments);

	// Validate intersections
	assert(list_is_empty(overlapping_intersections) ==1);
	printf("Test 5 (segments superposés): PASS\n");

	// Cleanup memory
	delete_list(overlapping_segments, free_segment);
	delete_list(overlapping_intersections, free);
	free(x15); free(y15); free(x16); free(y16);
	free(x17); free(y17); free(x18); free(y18);

    printf("Tous les tests ont réussi !\n");
}
//////////////////

static struct tree_t * initialize_events(const struct list_t * segments) {
	assert(segments);
	// TODO
	struct tree_t * events = new_tree();
	struct list_node_t * current = get_list_head(segments);

	while (current) {
		struct Segment * seg = get_list_node_data(current);
		struct Point * deb = get_endpoint1(seg);
		struct Point * fin = get_endpoint2(seg);

		// debut de l'evenement
		struct Event * debEvent = new_event(1, deb, seg, NULL);

		// fin de l'evenment
		struct Event * finEvent = new_event(2, fin, seg, NULL);

		//insertion dans l'arbre
		tree_insert(events, deb, debEvent, point_precedes);
		tree_insert(events, fin, finEvent, point_precedes);

		current = get_successor(current);
	}
	return events;

}
///////////////////
void test_initiliaze_events() {
	// Load segments from the input source
	struct list_t * test = load_segments("data/input");
	view_list(test, print_segment);
	if (!test) {
		ShowMessage( "Error: Could not load segments from input.\n", 1);
		return; // Handle error
	}

	// Initialize the event tree with the loaded segments
	struct tree_t * arbeTest = initialize_events(test);
	if (tree_is_empty(arbeTest) == 1) {
		ShowMessage("Error: Could not initialize events.\n",1);
		delete_list(test, free); // Clean up before returning
		return; // Handle error
	}
	print_point(get_tree_node_key(get_root(arbeTest)));
	view_tree(arbeTest, print_point, NULL);
	printf(" \n PASSED \n\n");
	// Clean up: free the event tree and the list of segments

}


void test_BentleyOttmann2() {
	printf("After here 1 \n");
	struct list_t * test = load_segments("data/input");
	printf("After here print list seg charge\n" );
	view_list(test, print_segment);
	struct list_t * resultat = BentleyOttmann(test);
	save_intersections("OttmanVer", resultat);
	printf("\n liste resultat bentley ottmann \n\n");
	view_list(resultat, print_point);
}


void test_algo() {
	printf("\n------***TEST ALGO***-------\n");
	//test_load_segment();
	printf("----------ALL PAIRS-------------------------\n");
	test_all_pairs();
	printf("\n------------SAVE INTERSECTION-----------------\n");
	//test_save_intersection();
	printf("\n---------test initialise event---------\n");
	//test_initiliaze_events();
	printf("------------BentleyOttmann----------\n");
	//test_BentleyOttmann();
	test_BentleyOttmann2();

	printf("\n-----------------------------------------\n");
}


///////////////////////////////////////////////////////////////////
/////////////////// TEST TREE ////////////////////////////////////
/////////////////////////////////////////////////////////////////

static struct tree_node_t * new_tree_node(void * key, void * data) {
	// TODO
	struct tree_node_t * nwArbre = malloc(sizeof(struct tree_node_t));
	nwArbre->data = data;
	nwArbre->key = key;
	return nwArbre;
}

void test_new_tree() {
	struct tree_t * tree = new_tree();
	assert(tree != NULL);
	assert(tree->root == NULL);
	assert(tree->size == 0);
	free(tree);
	printf("Test new tree Passed \n");
}

void test_new_tree_node(){
	struct tree_node_t * node= new_tree_node((void *)1,(void *)1);
	if (node->data!=(void*)1)
		printf("problem new_tree_node\n");
	else if (node->key!=(void*)1)
		printf("problem new_tree_node\n");
	else
		printf("test new_tree_node passed\n");
}

void test_getter_tree_node(){
	int problem=0;
	struct tree_node_t *node= new_tree_node((void *)1,(void *)1);
	if (get_tree_node_key(node)!=node->key){
		problem=1;
		printf("problem get_tree_node_key\n");
	}
	if (get_tree_node_data(node)!=node->data){
		problem=1;
		printf("problem get_tree_node_data\n");
	}
	if(get_left(node)!=NULL){
		problem=1;
		printf("problem get_left\n");
	}
	if(get_right(node)!=NULL){
		problem=1;
		printf("problem get_right\n");
	}
	if (problem==1)
		printf("test getter tree node failed\n");
	else
		printf("test getter tree node passed\n");
}

void test_setter_tree_node(){
	int problem=0;

	struct tree_node_t *node= new_tree_node((void *)1,(void *)1);
	set_tree_node_data(node,(void *)2);
	set_tree_node_key(node,(void *)2);
	struct tree_node_t *node2= new_tree_node((void *)1,(void *)1);
	struct tree_node_t *node3= new_tree_node((void *)4,(void *)4);
	set_left(node,node2);
	set_right(node,node3);
	if(get_tree_node_key(node)!=(void*)2){
		problem=1;
		printf("problem set_tree_node_key\n");
	}
	if(get_tree_node_data(node)!=(void*)2){
		problem=1;
		printf("problem set_tree_node_data\n");
	}
	if(get_left(node)!=node2){
		problem=1;
		printf("problem set_left\n");
	}
	if(get_right(node)!=node3){
		problem=1;
		printf("problem set_right\n");
	}
	if (problem==1)
		printf("test setter tree node failed\n");
	else
		printf("test setter tree node passed\n");
}


void test_tree_is_empty() {
	// Cas 1 : Arbre vide
	struct tree_t * tree = new_tree();
	assert(tree_is_empty(tree) == 1);
	printf("Test Cas 1 (arbre vide) : Réussi\n");

	// Cas 2 : Arbre non vide
	tree->root = malloc(sizeof(struct list_node_t));
	assert(tree->root != NULL);
	assert(tree_is_empty(tree) == 0);
	printf("Test Cas 2 (arbre non vide) : Réussi\n");

	// Libération de la mémoire allouée
	free(tree->root);
	free(tree);

	printf("Tous les tests pour tree_is_empty ont réussi.\n");
}
void test_getter_tree(){
	struct tree_t *t = new_tree();
	if (get_root(t)!=NULL)
		printf("problem get_root\n");
	else if(get_tree_size(t)!=0)
		printf("problem get_tree_size\n");
	else
		printf("test getter tree passed\n");
}

void test_change_tree_size(){
	int problem=0;
	struct tree_t *t = new_tree();
	increase_tree_size(t);
	if(get_tree_size(t)!=1){
		problem=1;
		printf("problem increase_tree_size\n");
	}
	decrease_tree_size(t);
	if(get_tree_size(t)!=0){
		problem=1;
		printf("problem decrease_tree_size\n");
	}
	if(problem==1)
		printf("test change tree size failed\n");
	else
		printf("test change tree size passed\n");
	}



void test_delete_tree_node() {

}


void test_tree() {
	test_new_tree();
	test_tree_is_empty();
	test_new_tree_node();
	test_getter_tree_node();
	test_change_tree_size();
}


///////////////////////////////////////////////////////////////////////
//////////////////////////////// MAIN /////////////////////////////////
///////////////////////////////////////////////////////////////////////
///
void test4() {
struct list_t * aux = load_segments("data/input");
	view_list(aux, print_segment);
}
void test_tree_insert() {

	struct tree_t * tree = new_tree();
	struct Rational data1 = {100, 1}, data2 = {50, 1}, data3 = {150, 1};
	struct Rational key1 = {10, 1}, key2 = {5, 1} , key3= {15, 1};
	tree_insert(tree, &key1, &data1, point_precedes);
	if (get_root(tree)== NULL || get_tree_node_key(get_root(tree)) != &key1) {
		printf("erreur 1");
	}

}


void test_tree_delete()
{
	struct tree_t * tree = new_tree();
	struct Rational data1 = {100, 1}, data2 = {50, 1}, data3 = {150, 1};
	struct Rational key1 = {10, 1}, key2 = {5, 1} , key3= {15, 1};
	tree_insert(tree, &key1, &data1, point_precedes);
	tree_insert(tree, &key2, &data2, point_precedes);
	tree_insert(tree, &key3, &data3, point_precedes);
	view_tree(tree,print_rational,get_tree_node_data);
	tree_remove(tree,&key1,point_precedes);
	view_tree(tree,print_rational,get_tree_node_data);
}


int main(int argc, char * argv[]) {
	//test_rational();
	//test_list();
	//test_geometry();

	//test_tree();
	//test_algo();
	//test4();
	//test_tree_insert();
	test_tree_delete();
	return 0;
}