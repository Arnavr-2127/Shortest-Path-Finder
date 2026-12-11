import osmnx as ox
import pandas as pd

ox.settings.requests_timeout=180
G=ox.graph_from_point((23.3850,85.3850),dist=7000,network_type="drive")
nodes,edges=ox.graph_to_gdfs(G)

nodes_df=nodes.reset_index()[["osmid","y","x"]].rename(columns={"osmid":"osm_id","y":"lat","x":"lon"})
edges_df=edges.reset_index()[["u","v","length"]].rename(columns={"u":"u_osm_id","v":"v_osm_id","length":"distance_m"})

nodes_df.to_csv("nodes.csv",index=False)
edges_df.to_csv("edges.csv",index=False)
print(f"Exported {len(nodes_df)} nodes and {len(edges_df)} edges.")
