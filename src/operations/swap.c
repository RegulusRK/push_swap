/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   swap.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rafcrist <rafcrist@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/23 15:08:59 by adrianda          #+#    #+#             */
/*   Updated: 2026/08/08 17:53:48 by rafcrist         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	swap_values(t_node **stack)
{
	t_node	*src;
	t_node	*dest;

	if (!*stack || !(*stack)->next)
		return ;
	src = *stack;
	dest = (*stack)->next;
	src->next = dest->next;
	dest->next = src;
	*stack = dest;
}

void	sa(t_push_swap *push_swap)
{
	if (!push_swap->stack_a || !push_swap->stack_a->next)
		return ;
	swap_values(&push_swap->stack_a);
	count_op(push_swap, OP_SA);
	ft_putstr_fd("sa\n", 1);
}

void	sb(t_push_swap *push_swap)
{
	if (!push_swap->stack_b || !push_swap->stack_b->next)
		return ;
	swap_values(&push_swap->stack_b);
	count_op(push_swap, OP_SB);
	ft_putstr_fd("sb\n", 1);
}

void	ss(t_push_swap *push_swap)
{
	if (!push_swap->stack_a || !push_swap->stack_a->next)
		return ;
	if (!push_swap->stack_b || !push_swap->stack_b->next)
		return ;
	swap_values(&push_swap->stack_a);
	swap_values(&push_swap->stack_b);
	count_op(push_swap, OP_SS);
	ft_putstr_fd("ss\n", 1);
}
