import { readFile } from 'node:fs/promises'
import { pathToFileURL } from 'node:url'

const endpoint = 'https://jan-drishti-gules.vercel.app/api/ledger?view=evidence'

export function summarize({ records }) {
  if (!Array.isArray(records)) throw Error('Expected a records array')
  const seen = new Set()
  const totals = { works: 0, unknown: 0, reportedZero: 0, reportedPositive: 0 }

  for (const row of records) {
    if (row.group !== 'projects') continue
    if (typeof row.id !== 'string' || !row.id.trim() || seen.has(row.id)) {
      throw Error('Missing or duplicate work ID')
    }
    seen.add(row.id)
    if (!Array.isArray(row.finance)) throw Error('Missing finance array')
    const fields = row.finance.filter(f => f.label === 'Reported expenditure')
    if (fields.length !== 1 || fields[0].unit !== 'INR') {
      throw Error('Expected one reported INR amount per work')
    }
    const amount = fields[0].value
    if (amount === null) totals.unknown++
    else if (amount === 0) totals.reportedZero++
    else if (Number.isFinite(amount) && amount > 0) totals.reportedPositive++
    else throw Error('Unexpected reported amount')
    totals.works++
  }
  if (!totals.works) throw Error('No project rows found')
  return totals
}

async function load(file) {
  if (file) return JSON.parse(await readFile(file, 'utf8'))
  const response = await fetch(endpoint, { signal: AbortSignal.timeout(15000) })
  if (!response.ok) throw Error('HTTP ' + response.status)
  return response.json()
}

if (process.argv[1] && import.meta.url === pathToFileURL(process.argv[1]).href) {
  console.table(summarize(await load(process.argv[2])))
}
