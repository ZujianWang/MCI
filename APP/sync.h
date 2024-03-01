/* Copyright placeholder. */

#ifndef __MCI2_SYNC_H__
#define __MCI2_SYNC_H__

struct word_queue_t {
	uintptr_t  qbuf;
	size_t     qsize;
	size_t     head_pos;
	size_t     tail_pos;
};

__STATIC_INLINE
int init_word_queue(struct word_queue_t* pq, void* buf, size_t bufsz)
{
	pq->qbuf     = (uintptr_t)buf;
	pq->qsize    = bufsz;
	pq->head_pos = 0;
	pq->tail_pos = 0;

	return 0;
}

__STATIC_INLINE
int dequeue_word(struct word_queue_t* pq, uint32_t *pword)
{
	if (pq->head_pos != pq->tail_pos) {
		*pword = *((uint32_t*)(pq->qbuf + pq->head_pos));
		pq->head_pos = (pq->head_pos + sizeof(uint32_t)) % pq->qsize;
		return (int)pq;
	}

	return 0;
}

__STATIC_INLINE
int enqueue_word(struct word_queue_t *pq, uint32_t word)
{
	if (((pq->tail_pos + sizeof(uint32_t)) % pq->qsize) != pq->head_pos) {
		*((uint32_t*)(pq->qbuf + pq->tail_pos)) = word;
		pq->tail_pos = (pq->tail_pos + sizeof(uint32_t)) % pq->qsize;
		return (int)pq;
	}

	return 0;
}

struct data_signal_t {
	uint32_t   op1;
	uint32_t   op2;
};

__STATIC_INLINE
int data_signal_set(struct data_signal_t *p_sig)
{
	uint32_t delta = (p_sig->op2 + 1) % 3;

	if (delta != p_sig->op1)
	    p_sig->op2 = delta;

	return (int)(p_sig->op1 - delta);
}

__STATIC_INLINE
int data_signal_get(struct data_signal_t *p_sig)
{
	if (p_sig->op1 != p_sig->op2) {
		p_sig->op1 = (p_sig->op1 + 1) % 3;
	}

	return (int)(p_sig->op2 - p_sig->op1);
}

#endif /*__MCI2_SYNC_H__ */