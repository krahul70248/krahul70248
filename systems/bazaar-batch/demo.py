"""Run a synthetic group purchase, then replay the final command."""
from tempfile import TemporaryDirectory
from batch import Market, Offer, quote


def money(paise):
    return f"INR {paise // 100}.{paise % 100:02d}"


def main():
    tiers = [(50, 9500), (100, 8200)]
    shops = [Offer("A", 40, 11000), Offer("B", 35, 9800), Offer("C", 25, 10500)]
    with TemporaryDirectory() as folder:
        market = Market(folder + "/market.db", clock=lambda: 100)
        market.create("lace", tiers, 30000, 200)
        for shop in shops:
            result = market.submit("lace", "join-" + shop.shop, shop)
            print(shop.shop, result["units"], result["status"])
        order = market.submit("lace", "confirm")
        print(order["status"], money(order["total_due"]), "saved", money(order["saving"]))
        for r in order["rows"]:
            print(r["shop"], "due", money(r["due"]), "saved", money(r["saving"]))
        print("Replay matches:", market.submit("lace", "confirm") == order)
        print("Without C:", quote(shops[:2], tiers, 30000)["status"])


if __name__ == "__main__":
    main()
