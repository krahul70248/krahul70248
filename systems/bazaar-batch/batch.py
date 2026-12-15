"""One supplier, one SKU per campaign. Money is integer paise."""
import json
import sqlite3
import time
from contextlib import closing
from dataclasses import asdict, dataclass


@dataclass(frozen=True)
class Offer:
    shop: str
    units: int
    solo_unit: int  # delivered price when buying alone


def positive(value):
    if type(value) is not int or not 0 < value <= 10**9:
        raise ValueError("expected a positive bounded integer")
    return value


def label(value):
    if not isinstance(value, str) or not value.strip() or len(value) > 80:
        raise ValueError("invalid identifier")
    return value


def validate(offer):
    label(offer.shop)
    positive(offer.units)
    positive(offer.solo_unit)


def quote(offers, tiers, freight):
    """Allocate freight by quantity using largest remainders, then test savings."""
    if type(freight) is not int or not 0 <= freight <= 10**9:
        raise ValueError("invalid freight")
    tiers = sorted((positive(q), positive(p)) for q, p in tiers)
    if not tiers or len({q for q, _ in tiers}) != len(tiers):
        raise ValueError("missing or duplicate tier")
    if any(a[1] < b[1] for a, b in zip(tiers, tiers[1:])):
        raise ValueError("unit price must not rise with volume")
    offers = sorted(offers, key=lambda o: o.shop)
    for o in offers:
        validate(o)
    if len({o.shop for o in offers}) != len(offers):
        raise ValueError("duplicate shop")
    total = sum(o.units for o in offers)
    eligible = [p for q, p in tiers if q <= total]
    if not eligible:
        return dict(status="SHORT", units=total, missing=tiers[0][0] - total)
    price = eligible[-1]
    shares = [divmod(freight * o.units, total) for o in offers]
    extra = freight - sum(base for base, _ in shares)
    order = sorted(range(len(offers)), key=lambda i: (-shares[i][1], offers[i].shop))
    winners = set(order[:extra])
    rows = []
    for i, o in enumerate(offers):
        shipping = shares[i][0] + int(i in winners)
        due = o.units * price + shipping
        rows.append(dict(shop=o.shop, units=o.units, shipping=shipping,
                         due=due, saving=o.units * o.solo_unit - due))
    return dict(status="READY" if all(r["saving"] > 0 for r in rows) else "BLOCKED",
                units=total, unit_price=price, rows=rows,
                total_due=total * price + freight,
                saving=sum(r["saving"] for r in rows))


SCHEMA = """
CREATE TABLE IF NOT EXISTS campaigns(
    id TEXT PRIMARY KEY, terms TEXT NOT NULL, deadline INTEGER NOT NULL,
    receipt TEXT
);
CREATE TABLE IF NOT EXISTS offers(
    campaign TEXT REFERENCES campaigns(id), shop TEXT, units INTEGER NOT NULL,
    solo_unit INTEGER NOT NULL, PRIMARY KEY(campaign, shop)
);
CREATE TABLE IF NOT EXISTS commands(
    campaign TEXT REFERENCES campaigns(id), token TEXT, payload TEXT NOT NULL,
    response TEXT NOT NULL, PRIMARY KEY(campaign, token)
);
"""


class Market:
    def __init__(self, path, clock=time.time):
        self.path, self.clock = path, clock
        with closing(self.connect()) as db:
            db.executescript(SCHEMA)

    def connect(self):
        db = sqlite3.connect(self.path, timeout=10)
        db.execute("PRAGMA foreign_keys=ON")
        return db

    def create(self, campaign, tiers, freight, deadline):
        label(campaign)
        tiers = list(tiers)
        quote([], tiers, freight)
        if type(deadline) is not int or deadline <= self.clock():
            raise ValueError("deadline must be in the future")
        with closing(self.connect()) as db, db:
            db.execute("INSERT INTO campaigns VALUES (?,?,?,NULL)",
                       (campaign, json.dumps([tiers, freight]), deadline))

    def submit(self, campaign, token, offer=None):
        """Pass an Offer to join, or omit it to attempt finalization."""
        label(campaign)
        label(token)
        if offer is not None:
            validate(offer)
        payload = json.dumps(asdict(offer) if offer is not None else None)
        with closing(self.connect()) as db, db:
            # Serialize the snapshot, decision and replay record together.
            db.execute("BEGIN IMMEDIATE")
            old = db.execute("SELECT payload,response FROM commands WHERE campaign=? AND token=?",
                             (campaign, token)).fetchone()
            if old:
                if old[0] != payload:
                    raise ValueError("token reused for a different command")
                return json.loads(old[1])
            row = db.execute("SELECT terms,deadline,receipt FROM campaigns WHERE id=?",
                             (campaign,)).fetchone()
            if not row:
                raise KeyError(campaign)
            terms, deadline, receipt = row
            if receipt:
                if offer is not None:
                    raise ValueError("campaign closed")
                result = json.loads(receipt)
            elif self.clock() >= deadline:
                raise ValueError("campaign expired")
            else:
                if offer is not None:
                    db.execute("INSERT INTO offers VALUES (?,?,?,?)",
                               (campaign, offer.shop, offer.units, offer.solo_unit))
                rows = db.execute("SELECT shop,units,solo_unit FROM offers WHERE campaign=?",
                                  (campaign,))
                result = quote([Offer(*r) for r in rows], *json.loads(terms))
                if offer is None and result["status"] == "READY":
                    result["status"] = "FINAL"
                    db.execute("UPDATE campaigns SET receipt=? WHERE id=?",
                               (json.dumps(result), campaign))
            db.execute("INSERT INTO commands VALUES (?,?,?,?)",
                       (campaign, token, payload, json.dumps(result)))
            return result
