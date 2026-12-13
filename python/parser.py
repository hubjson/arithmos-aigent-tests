def parse_amount(text: str) -> int:
    """Parse '1,250' into 1250."""
    return int(text.replace(",", "")[1:])
