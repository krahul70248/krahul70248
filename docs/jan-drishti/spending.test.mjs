import test from 'node:test'
import assert from 'node:assert/strict'
import { summarize } from './spending.mjs'

const work = (id, value) => ({
  id, group: 'projects',
  finance: [{ label: 'Reported expenditure', value, unit: 'INR' }]
})

test('keeps unknown, zero and positive amounts separate and excludes budgets', () => {
  const records = [work('a', null), work('b', 0), work('c', 12.5), { group: 'budgets' }]
  assert.deepEqual(summarize({ records }), {
    works: 3, unknown: 1, reportedZero: 1, reportedPositive: 1
  })
})

test('rejects duplicate work IDs', () => {
  assert.throws(() => summarize({ records: [work('a', 0), work('a', 0)] }), /duplicate/)
})

test('rejects unexpected values instead of coercing them to zero', () => {
  for (const value of ['', '0', false, undefined, -1, Infinity]) {
    assert.throws(() => summarize({ records: [work('a', value)] }), /amount/)
  }
})

test('flags missing metrics, changed units and an empty scope', () => {
  const row = work('a', 5)
  row.finance[0].unit = 'USD'
  assert.throws(() => summarize({ records: [row] }), /INR/)
  row.finance = []
  assert.throws(() => summarize({ records: [row] }), /INR/)
  assert.throws(() => summarize({ records: [] }), /No project/)
})
