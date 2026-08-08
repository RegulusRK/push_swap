/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   medium_sort.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adrianda <adrianda@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/08 15:53:05 by adrianda          #+#    #+#             */
/*   Updated: 2026/08/08 19:42:48 by adrianda         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "medium.h"

static void	push_chunks_to_b(t_push_swap *push_swap, int chunk_base)
{
	int		chunk_limit;
	int		pushed;
	int		rank;

	pushed = 0;
	chunk_limit = chunk_base;
	while (stack_size(push_swap->stack_a) > 3)
	{
		rank = get_rank(push_swap, push_swap->stack_a);
		if (rank < chunk_limit)
		{
			pb(push_swap);
			pushed++;
			if (pushed >= chunk_limit)
				chunk_limit = chunk_limit + chunk_base;
		}
		else
			ra(push_swap);
	}
}

void	medium_sort(t_push_swap *push_swap)
{
	int	stack_len;
	int	chunk_base;

	if (is_sorted(push_swap->stack_a))
		return ;
	stack_len = stack_size(push_swap->stack_a);
	chunk_base = chunk_size(stack_len);
	push_chunks_to_b(push_swap, chunk_base);
	if (!is_sorted(push_swap->stack_a))
		sort_three(push_swap);
	push_all_to_a(push_swap);
	final_alignment(push_swap);
}
