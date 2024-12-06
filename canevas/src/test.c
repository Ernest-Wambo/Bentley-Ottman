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
	return 0;
}

int test_gte(){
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
	return 0;
}
int test_lte(){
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
	return 0;
}

int test_eq(){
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
	return 0;
}

int test_neq(){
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
	return 0;
}

int test_radd(){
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
  return 0;
  }

int test_rsub(){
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
  return 0;
}

int test_rdiv(){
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
  return 0;
}

int test_rmul(){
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
  return 0;
  }

int test_rmin(){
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
  return 0;
  }

int test_rmax(){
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
  return 0;
  }

int test_rational(){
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
  return 0;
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
	void * test_data = (void *) 4;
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
	void * data1 = (void *) 4;
	void * data2 = (void *) 9;

	struct list_node_t * node1 = new_list_node(&data1);
	struct list_node_t * node2 = new_list_node(&data2);

	node1->successor = node2;
	struct list_node_t * aux = get_successor(node1);


	// cas pour un noeud avec successeur si ça marche pour deux normalement ça marche pour tous et le cas a un seul
	// noeud est traite plus bas !!

	if(aux == node2) {
		printf("successor retrieved !");
	}
	else
		printf("successor not retrieved !");

	// Test cas d'un noeud sans successeur qui est aussi valable pour une liste a un seul element
	if (get_successor(node2) == NULL){
		printf("Test passed no successor for the last element node or one element list.\n");
	} else {
		printf("Test failed, successor should be null for last or single element list !.\n");
	}

	free(node1);
	free(node2);
}

void test_get_predecessor() {
	void * data1 = (void *) 4;
	void * data2 = (void *) 9;

	struct list_node_t * node1 = new_list_node(&data1);
	struct list_node_t * node2 = new_list_node(&data2);
	struct list_t * L = new_list();
	list_insert_first(L, data1);
	list_insert_last(L, data2);
//	node1->predecessor = node2;
	struct list_node_t * aux = get_predecessor(node2);


// cas pour noeud ayant un predecessor
	if(aux == node2) {
		printf("predecessor retrieved correctly \n!");
	}
	else
		printf("predecessor not retrieved !\n");
// cas pour le premiere noeud qui marche pour la liste a un element
	if (get_predecessor(node2) == NULL){
		printf("Test passed no predecessor for the first element node or one element list.\n");
	} else {
		printf("Test failed, predecessor should be null for first or single element list !.\n");
	}
	free(node1);
	free(node2);
}

int test_list() {
	test_new_list_node();
	test_list_insert_last();
	test_get_list_node_data();
	test_get_successor();
	test_get_predecessor();
	return 0;
}

///////////////////////////////////////////////////////////////////////
//////////////////////////////// LIST /////////////////////////////////
///////////////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////////////////////
/////////////////////////////// TEST GEOMETRY ///////////////////////////////
/////////////////////////////////////////////////////////////////////////////
	int test_new_point(){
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
    return 0;
}
int test_getter_geometry_point(){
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
    return 0;
}

int test_setter_geometry_point(){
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
    return 0;
}

int test_new_segment(){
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
    return 0;
}



int test_getter_geometry_segment()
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
	return 0;
}

int test_setter_geometry_segment()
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
	return 0;
}

int test_geometry(){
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
	return 0;
}

///////////////////////////////////////////////////////////////////////
//////////////////////////////// MAIN /////////////////////////////////
///////////////////////////////////////////////////////////////////////

int main(int argc, char*argv[]) {
	test_rational();
	//test_list();
	test_geometry();
}