from dataclasses import dataclass, field
VEHICLE_CAPACITIES = {"S": 10, "M": 20, "L": 30}
INF = 1 << 62


@dataclass
class VehicleRoute:
    vehicle_id: int
    vehicle_type: str
    capacity: int
    current_junction: int
    junctions: list[int]
    total_time: int = 0
    street_ids: list[int] = field(default_factory=list)
    cleaned_street_ids: list[int] = field(default_factory=list)


@dataclass
class Solution:
    routes: list[VehicleRoute]


