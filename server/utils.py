def pack_month(m: str | int) -> str:
    return f'{int(m):02d}'


def increment_month(m: str | int) -> str:
    incremented_month = (int(m) % 12) + 1
    return pack_month(incremented_month)


def increment_month_date(date_string: str) -> str:
    year, month = date_string.split("-")
    incremented_month = increment_month(month)
    return f'{year if month != "12" else int(year) + 1}-{incremented_month}'


def convert_to_year_quarter(year_quarter_dec: float | str) -> str:
    year_quarter_float = float(year_quarter_dec)
    year = int(year_quarter_float)
    decimal_part = year_quarter_float - year

    if 0.0 <= decimal_part < 0.25:
        quarter = "Q1"
    elif 0.25 <= decimal_part < 0.5:
        quarter = "Q2"
    elif 0.5 <= decimal_part < 0.75:
        quarter = "Q3"
    elif 0.75 <= decimal_part < 1.0:
        quarter = "Q4"
    else:
        raise ValueError("Invalid fractional part for quarter.")

    return f"{year}{quarter}"
