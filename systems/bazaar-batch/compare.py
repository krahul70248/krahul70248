"""Compare a proposed basket from Excel CSV. This never writes an order."""
import argparse
import csv
import re
from decimal import Decimal
from batch import Offer, quote


def paise(text):
    if not re.fullmatch(r"[0-9]{1,8}(?:[.][0-9]{1,2})?", text):
        raise ValueError("use rupees like 99 or 99.50")
    return int(Decimal(text) * 100)


def rupees(value):
    return format(Decimal(value) / 100, ".2f")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("csv_path")
    parser.add_argument("--freight", required=True, help="total delivery cost in rupees")
    parser.add_argument("--tier", action="append", required=True, help="minimum:unit_price")
    args = parser.parse_args()
    try:
        tiers = []
        for item in args.tier:
            minimum, price = item.split(":")
            tiers.append((int(minimum), paise(price)))
        with open(args.csv_path, encoding="utf-8-sig", newline="") as source:
            reader = csv.DictReader(source)
            if reader.fieldnames != ["shop", "units", "solo_rupees"]:
                raise ValueError("expected shop,units,solo_rupees")
            offers = []
            for line, row in enumerate(reader, 2):
                if None in row or None in row.values():
                    raise ValueError(f"invalid CSV row {line}")
                offers.append(Offer(row["shop"].strip(), int(row["units"]),
                                    paise(row["solo_rupees"].strip())))
        result = quote(offers, tiers, paise(args.freight))
    except (ValueError, OSError, csv.Error) as exc:
        parser.error(str(exc))
    print(result["status"], "| units", result["units"])
    if result["status"] == "SHORT":
        print("Additional units needed:", result["missing"])
        return
    print("Shop | Units | Shipping INR | Due INR | Saving INR")
    for row in result["rows"]:
        print(row["shop"], row["units"], rupees(row["shipping"]),
              rupees(row["due"]), rupees(row["saving"]), sep=" | ")
    print("Group saves INR", rupees(result["saving"]))
    if result["status"] == "BLOCKED":
        print("At least one shop would break even or lose money.")


if __name__ == "__main__":
    main()
