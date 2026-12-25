import pandas as pd


def handle_df_nils(df):
    return df.replace('', float('nan')).replace('.', float('nan')) \
        .replace('#NA', float('nan')).dropna(axis=0, how='all').astype(float)


def merge_dfs(preexisting_df, new_df):
    if not preexisting_df.columns.all() == new_df.columns.all():
        raise ValueError("DataFrames must have the same columns.")

    if not preexisting_df.index.name == new_df.index.name:
        raise ValueError("DataFrames must have the same index names.")

    columns = preexisting_df.columns
    index_name = preexisting_df.index.name
    preexisting_df_index = preexisting_df.index.tolist()
    new_df_index = new_df.index.tolist()

    if not all(a == b for a, b in zip(preexisting_df_index, new_df_index)):
        raise ValueError("Dataframes must start at the same index "
                         "and one DataFrame index must be a subset of the other.")

    merged_df = pd.DataFrame(columns=columns)

    # set index on the merged df to the input df with the longest index
    merged_df[index_name] = new_df_index if len(new_df_index) >= len(preexisting_df_index) else preexisting_df_index
    merged_df = merged_df.set_index(index_name)

    for col in columns:
        preexisting_df_row_count = preexisting_df[col].shape[0]
        new_df_row_count = new_df[col].shape[0]

        # choose longer column (with more data)
        merged_df[col] = new_df[col] if new_df_row_count >= preexisting_df_row_count else preexisting_df[col]

    return merged_df
