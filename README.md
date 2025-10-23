# Task 3 - Neighborhood Check

## Description

The goal of this task is to identify and group people who live in the same neighborhood from a provided CSV file.
Participants will be given a CSV file containing a list of names and addresses. Your program must process this data
to form the minimal number of neighborhood groups possible, following the defined rules. The final output should be
a new CSV file listing the identified neighborhoods and the people within them.

## Neighborhood Rules

A neighborhood is defined by one of two conditions:

- **Proximity**: Any people who are within a specified distance of a set place, as provided by a parameter,
are considered to be in the same neighborhood.
- **Same ZIP Code**: Any two people with the exact same ZIP code are considered to be in the same neighborhood.
- **Exclusivity**: Person can be a member of only one neighborhood.

The objective is to create the **fewest possible neighborhoods**. Here is how to determine neighborhoods:
1. Set a point in space. All the people that are within specified distance from it are in a neighborhood.
If you can't meet the proximity condition, then the same ZIP code condition applies.
2. If people are far from one another but they share the same ZIP code, they are in a neighborhood.

> [!NOTE] Distance calculation
> Assume the Earth is a perfect sphere with an uniform radius of 637100 meters.

> [!NOTE]
> The calculation of distance must also account for elevation. Assume shortest line between two locations.

## Input

The program will receive two command line arguments:
- proximity: distance between that is considered a neighborhood, expressed it meters
- csv file: path to the tested csv file

CSV data:
- First name: Given name. Example `Alice`
- Last name: Family name. Example `Smith`
- Latitude: North-south position with Equator being the starting (0.00) point. Example `10.7128` is located north of Equator
- Longitude: East-west position with Prime Meridian (Greenwich) being the starting point (0.00). Example `-74.0060` is located west of Prime Meridian
- Address: Address that is used to easily locate the entrance. Example `123 Main St`
- Elevation: given in meters above the sea level. Example `10` is 10 meters above the sea level

## Usage

```bash
# C++
./Task3/build/Main <distance> <input_file.csv>

# Python
python Task3 <distance> <input_file.csv>
```

Example:
```bash
# C++
./Task3/build/Main 1000 citizen_location.csv

# Python
python Task3/main.py 1000 citizen_location.csv
```

> [!NOTE] Potential Data Issues
> Participants are responsible for handling a variety of data issues that may be present in the CSV file.
> Invalid entries such as invalid coordinates should be ignored and not included in the final output.

## Output

The final result should be output to the standard output with the following format:

```
Person 1,Person 2,Person 3
Person 4
Person 5,Person 6
```

Each row should represent a single neighborhood with a list of the names of all people who belong to that neighborhood.
Invalid entries from the input file should not be included. The list of users in each of the neighborhoods should be
sorted ascending (A->Z) based on first name. The lines of output should be sorted alphabetically by the first entry in
the list.

## Example test cases

### Example 1

Usage:
```bash
# C++
./Task3/build/Main 1000 test/test1.csv

# Python
python Task3/main.py 1000 test/test1.csv
```

Data set:
```
First Name,Last Name,Latitude,Longitude,Elevation,Address,ZIP code
Alice,Smith,10.7128,-74.0060,10,123 Main St,10001
Bob,Johnson,40.7130,-24.0055,12,456 Elm St,10001
Carol,Williams,30.7142,-74.0070,15,789 Oak St,10002
David,Jones,10.7150,-74.0080,8,321 Pine St,10002
Eve,Brown,74.7165,-74.0090,20,654 Maple St,10003
Frank,Davis,28.7170,-53.0100,18,987 Cedar St,10003
Grace,Miller,40.7180,18.0110,25,159 Spruce St,10004
```

Output
```
Alice Smith,Bob Johnson
Carol Williams,David Jones
Eve Brown,Frank Davis
Grace Miller
```

Explanation
- Created new neighborhood for Alice Smith.
- Added Bob Johnson to neighborhood based on ZIP code.
- Created new neighborhood for Carol Williams.
- Added David Jones to neighborhood based on ZIP code.
- Created new neighborhood for Eve Brown.
- Added Frank Davis to neighborhood based on ZIP code.
- Created new neighborhood for Grace Miller.

### Example 2

Usage:
```bash
# C++
./Task3/build/Main 1000 test/test2.csv

# Python
python Task3/main.py 1000 test/test2.csv
```

Data set:
```
First Name,Last Name,Latitude,Longitude,Elevation,Address,ZIP code
Alice,Smith,40.7128,-74.0060,10,123 Main St,10001
Bob,Johnson,40.7130,-74.0055,12,456 Elm St,10001
Carol,Williams,40.7142,-74.0070,15,789 Oak St,10002
David,Jones,38.7150,-72.0080,8,321 Pine St,10002
Eve,Brown,40.7165,-74.0090,20,654 Maple St,10003
Frank,Davis,38.7170,-72.0100,18,987 Cedar St,10003
Grace,Miller,40.7180,-74.0110,25,159 Spruce St,10004
```

Output
```
Alice Smith,Bob Johnson,Carol Williams,Eve Brown,Grace Miller
David Jones,Frank Davis
```

Explanation
- Created new neighborhood for Alice Smith.
- Added Bob Johnson to neighborhood based on proximity.
- Added Carol Williams to neighborhood based on proximity.
- Created new neighborhood for David Jones.
- Added Eve Brown to neighborhood based on proximity.
- Added Frank Davis to neighborhood based on proximity.
- Added Grace Miller to neighborhood based on proximity.

### Example 3

Usage:
```bash
# C++
./Task3/build/Main 1000 test/test3.csv

# Python
python Task3/main.py 1000 test/test3.csv
```

Data set:
```
First Name,Last Name,Latitude,Longitude,Elevation,Address,ZIP code
Alice,Smith,40.7128,-74.0060,22,123 Main St,10001
Bob,Johnson,40.7130,-74.0055,1,456 Elm St,10001
Carol,Williams,40.7142,-74.0070,1250,789 Oak St,10002
David,Jones,40.7150,-74.0080,8,321 Pine St,10002
Eve,Brown,40.7165,-74.0090,20,654 Maple St,10003
Frank,Davis,40.7170,-74.0100,18,987 Cedar St,10003
Grace,Miller,40.7180,-74.0110,2500,159 Spruce St,10004
```

Output
```
Alice Smith,Bob Johnson,David Jones,Eve Brown,Frank Davis
Carol Williams
Grace Miller
```

Explanation
- Created new neighborhood for Alice Smith.
- Added Bob Johnson to neighborhood based on ZIP code.
- Created new neighborhood for Carol Williams.
- Added David Jones to neighborhood based on proximity.
- Added Eve Brown to neighborhood based on proximity.
- Added Frank Davis to neighborhood based on proximity.
- Created new neighborhood for Grace Miller.
