def pack_month(m: str | int) -> str:
    return f'{int(m):02d}'


def increment_month(m: str | int) -> str:
    incremented_month = (int(m) % 12) + 1
    return pack_month(incremented_month)


def increment_month_date(date_string: str) -> str:
    year, month = date_string.split("-")
    incremented_month = increment_month(month)
    return f'{year if month != "12" else int(year) + 1}-{incremented_month}'
