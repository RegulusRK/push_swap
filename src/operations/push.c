/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rafcrist <rafcrist@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/23 15:08:24 by adrianda          #+#    #+#             */
/*   Updated: 2026/08/08 17:53:15 by rafcrist         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	push_values(t_node **src, t_node **dest)
{
	t_node	*temp;

	if (!*src)
		return ;
	temp = *src;
	*src = (*src)->next;
	temp->next = *dest;
	*dest = temp;
}

void	pa(t_push_swap *push_swap)
{
	if (!push_swap->stack_b)
		return ;
	push_values(&push_swap->stack_b, &push_swap->stack_a);
	count_op(push_swap, OP_PA);
	ft_putstr_fd("pa\n", 1);
}

void	pb(t_push_swap *push_swap)
{
	if (!push_swap->stack_a)
		return ;
	push_values(&push_swap->stack_a, &push_swap->stack_b);
	count_op(push_swap, OP_PB);
	ft_putstr_fd("pb\n", 1);
}
