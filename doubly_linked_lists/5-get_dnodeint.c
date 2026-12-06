#include "lists.h"

/**
 * get_dnodeint_at_index - Gets a node at an index
 * @head: Pointer to the first node
 * @index: Index of the node
 *
 * Return: Address of the node or NULL
 */
dlistint_t *get_dnodeint_at_index(dlistint_t *head,
		unsigned int index)
{
	unsigned int i = 0;

	while (head != NULL)
	{
		if (i == index)
			return (head);

		i++;
		head = head->next;
	}
	return (NULL);
}
