#ifndef _LIST_H_
#define _LIST_H_


struct cell
{
  void *element;
  list next;
};

typedef struct cell *list;


extern list cons(void *element, list l);
extern list cdr_and_free(list l);

#endif /* _LIST_H_ */