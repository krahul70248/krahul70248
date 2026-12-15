import random
import sqlite3
import tempfile
import threading
import unittest
from concurrent.futures import ThreadPoolExecutor
from batch import Market, Offer, quote


class Pricing(unittest.TestCase):
    def test_positive_total_can_hide_a_loss(self):
        result = quote([Offer("A", 40, 11000), Offer("B", 35, 9800)],
                       [(50, 9500), (100, 8200)], 30000)
        self.assertEqual(result["status"], "BLOCKED")
        self.assertEqual(result["saving"], 40500)
        self.assertEqual(result["rows"][1]["saving"], -3500)

    def test_tie_break_and_break_even(self):
        result = quote([Offer(x, 1, 11) for x in "CBA"], [(3, 10)], 1)
        self.assertEqual([r["shipping"] for r in result["rows"]], [1, 0, 0])
        self.assertEqual(result["status"], "BLOCKED")

    def test_reject_bad_data(self):
        for value in [False, 0, -1, 1.1]:
            with self.assertRaises(ValueError):
                quote([Offer("A", value, 10)], [(1, 1)], 0)
        for tiers in [[], [(1, 5), (1, 4)], [(1, 5), (2, 6)]]:
            with self.assertRaises(ValueError):
                quote([], tiers, 0)

    def test_1000_generated_baskets(self):
        rng = random.Random(49)
        for _ in range(1000):
            offers = [Offer(str(i), rng.randint(1, 100), rng.randint(1, 300))
                      for i in range(rng.randint(1, 20))]
            freight = rng.randrange(10000)
            result = quote(offers, [(1, 90), (100, 70)], freight)
            self.assertEqual(result, quote(reversed(offers), [(1, 90), (100, 70)], freight))
            rows = result["rows"]
            self.assertEqual(sum(r["shipping"] for r in rows), freight)
            self.assertEqual(sum(r["due"] for r in rows), result["total_due"])
            self.assertEqual(sum(o.units * o.solo_unit for o in offers),
                             result["total_due"] + result["saving"])
            self.assertEqual(result["status"] == "READY", min(r["saving"] for r in rows) > 0)


class Transactions(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.now = 1
        self.market = Market(tmp.name + "/db", lambda: self.now)
        self.market.create("x", [(2, 100)], 0, 10)
        self.send = lambda *args: self.market.submit("x", *args)
        self.a = Offer("A", 1, 200)
        self.b = Offer("B", 1, 200)

    def test_expiry_and_replay(self):
        first = self.send("a", self.a)
        self.assertEqual(first["missing"], 1)
        self.now = 10
        self.assertEqual(self.send("a", self.a), first)
        with self.assertRaisesRegex(ValueError, "expired"):
            self.send("b", self.b)

    def test_token_conflict_and_unique_member(self):
        self.send("a", self.a)
        with self.assertRaisesRegex(ValueError, "token"):
            self.send("a", self.b)
        with self.assertRaises(sqlite3.IntegrityError):
            self.send("b", self.a)
        self.assertEqual(self.send("b", self.b)["units"], 2)

    def test_blocked_close_and_restart(self):
        self.send("a", self.a)
        self.assertEqual(self.send("early")["status"], "SHORT")
        self.send("b", self.b)
        self.assertEqual(self.send("early")["status"], "SHORT")
        final = self.send("fresh")
        self.assertEqual(final["status"], "FINAL")
        restarted = Market(self.market.path, lambda: 11)
        self.assertEqual(restarted.submit("x", "another"), final)
        with self.assertRaisesRegex(ValueError, "closed"):
            self.send("late", Offer("C", 1, 500))

    def test_concurrent_duplicate_retries(self):
        barrier = threading.Barrier(12)
        def retry(_):
            barrier.wait(timeout=10)
            return self.send("a", self.a)
        with ThreadPoolExecutor(12) as workers:
            results = list(workers.map(retry, range(12)))
        self.assertEqual(len({r["units"] for r in results}), 1)
        self.assertEqual(self.send("b", self.b)["units"], 2)

    def test_last_join_races_close(self):
        self.send("a", self.a)
        self.send("b", self.b)
        barrier = threading.Barrier(2)
        def race(join):
            barrier.wait(timeout=10)
            if not join:
                return self.send("close")
            try:
                return self.send("c", Offer("C", 1, 200))
            except ValueError as exc:
                self.assertEqual(str(exc), "campaign closed")
                return None
        with ThreadPoolExecutor(2) as workers:
            joined, final = workers.map(race, [True, False])
        self.assertEqual(final["units"], 3 if joined else 2)
        self.assertEqual(self.send("read"), final)

    def test_rollback_after_receipt_write(self):
        self.send("a", self.a)
        self.send("b", self.b)
        db = self.market.connect()
        self.addCleanup(db.close)
        db.execute("""CREATE TRIGGER fail BEFORE INSERT ON commands
                      BEGIN SELECT RAISE(ABORT, 'simulated failure'); END""")
        with self.assertRaises(sqlite3.IntegrityError):
            self.send("confirm")
        db.execute("DROP TRIGGER fail")
        self.assertEqual(self.send("c", Offer("C", 1, 200))["units"], 3)
