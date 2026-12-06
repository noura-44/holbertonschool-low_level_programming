#include "lists.h"

/**
 * free_dlistint - Frees all nodes in a list
 * @head: Pointer to the first node
 */
void free_dlistint(dlistint_t *head)
{
	dlistint_t *temp;

	while (head != NULL)
	{
		temp = head->next;
		free(head);
		head = temp;
	}
}
