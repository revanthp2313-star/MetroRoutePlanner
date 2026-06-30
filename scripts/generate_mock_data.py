import random
import csv
import math
import os

indian_stations = [
    "Rajiv Chowk", "Lajpat Nagar", "Karol Bagh", "Hauz Khas", "Connaught Place", 
    "Andheri East", "Bandra Kurla Complex", "MG Road", "Indiranagar", "Jayanagar", 
    "Ameerpet", "Hitech City", "Salt Lake Sector V", "Park Street", "Esplanade", 
    "Shivaji Nagar", "Dadar", "Thane", "Borivali", "Ghatkopar", 
    "Kashmere Gate", "Chandni Chowk", "Vasant Vihar", "Dwarka Sector 21", "Noida City Centre", 
    "Botanical Garden", "Vaishali", "Anand Vihar", "New Delhi", "Secunderabad", 
    "Majestic", "Koramangala", "Whitefield", "Hebbal", "Electronic City", 
    "Madhapur", "Jubilee Hills", "Banjara Hills", "Kukatpally", "Miyapur", 
    "LB Nagar", "Tarnaka", "Dum Dum", "Kavi Subhash", "Howrah", 
    "Sealdah", "Rabindra Sadan", "Kalighat", "Dakshineswar", "Navi Mumbai"
]

stations_list = []
random.seed(42)

for station_id, station_name in enumerate(indian_stations, start=1):
    x_coord = round(random.uniform(-20, 20), 2)
    y_coord = round(random.uniform(-20, 20), 2)
    stations_list.append((station_id, station_name, x_coord, y_coord))

os.makedirs('../data', exist_ok=True)

with open('../data/stations.csv', 'w', newline='', encoding='utf-8') as stations_file:
    csv_writer = csv.writer(stations_file)
    csv_writer.writerow(["ID", "Name", "X", "Y"])
    csv_writer.writerows(stations_list)

metro_lines = ["Red Line", "Blue Line", "Green Line", "Yellow Line", "Purple Line"]
connections_list = []

all_station_ids = list(range(1, 51))
random.shuffle(all_station_ids)

for line_index, current_line_name in enumerate(metro_lines):
    stations_on_this_line = all_station_ids[line_index*10:(line_index+1)*10]
    for station_index in range(len(stations_on_this_line) - 1):
        source_station = stations_on_this_line[station_index]
        destination_station = stations_on_this_line[station_index+1]
        
        source_data = next(station for station in stations_list if station[0] == source_station)
        dest_data = next(station for station in stations_list if station[0] == destination_station)
        
        straight_line_distance = round(math.hypot(source_data[2] - dest_data[2], source_data[3] - dest_data[3]), 2)
        estimated_travel_time = round(straight_line_distance * 1.5, 2)
        
        connections_list.append((source_station, destination_station, straight_line_distance, estimated_travel_time, current_line_name, 1))

interchange_hubs = [(5, 15), (15, 25), (25, 35), (35, 45), (10, 30), (20, 40)]
for hub_start, hub_end in interchange_hubs:
    hub_start_data = next(station for station in stations_list if station[0] == hub_start)
    hub_end_data = next(station for station in stations_list if station[0] == hub_end)
    
    hub_distance = round(math.hypot(hub_start_data[2] - hub_end_data[2], hub_start_data[3] - hub_end_data[3]), 2)
    hub_travel_time = round(hub_distance * 1.5, 2)
    
    connections_list.append((hub_start, hub_end, hub_distance, hub_travel_time, "Interchange Walkway", 1))

with open('../data/edges.csv', 'w', newline='', encoding='utf-8') as connections_file:
    csv_writer = csv.writer(connections_file)
    csv_writer.writerow(["Src", "Dest", "Distance", "Time", "LineName", "Bidirectional"])
    csv_writer.writerows(connections_list)
