from fastapi import FastAPI, HTTPException
from fastapi.middleware.cors import CORSMiddleware
from pydantic import BaseModel
from pathlib import Path
from typing import Literal
import subprocess
import os
import json
app = FastAPI(title="Rubiks Cube Solver API")
app.add_middleware(
    CORSMiddleware,
    allow_origins=[
        "http://localhost:8080",
        "http://127.0.0.1:8080", "https://rubiks-cube-solver-blue.vercel.app"
    ],
    allow_credentials=False,
    allow_methods=["*"],
    allow_headers=["*"],
)
CPP_EXE = (
    Path(__file__).resolve().parent.parent
    / "RubicsCubeSolver-main"
    / ("cube_api.exe" if os.name == "nt" else "cube_api")
)
VALID_MOVES = {
    face + suffix
    for face in "UDLRFB"
    for suffix in ("", "'", "2")
}
class SolveRequest(BaseModel):
    algorithm: Literal["BFS", "DFS"] = "BFS"
    scramble: list[str]
@app.get("/")
def home():
    return {
        "status": "Backend is running",
        "solver_available": CPP_EXE.exists()
    }
@app.post("/solve")
def solve_cube(request: SolveRequest):
    if not CPP_EXE.exists():
        raise HTTPException(
            status_code=500,
            detail="C++ executable not found"
        )
    if len(request.scramble) > 4:
        raise HTTPException(
            status_code=400,
            detail="Maximum 4 scramble moves supported currently"
        )
    if any(move not in VALID_MOVES for move in request.scramble):
        raise HTTPException(
            status_code=400,
            detail="Invalid cube move"
        )
    command = [
        str(CPP_EXE),
        request.algorithm,
        *request.scramble
    ]
    try:
        result = subprocess.run(
            command,
            capture_output=True,
            text=True,
            timeout=20,
            cwd=str(CPP_EXE.parent)
        )
        for line in result.stdout.splitlines():
            if line.startswith("RESULT_JSON:"):
                data = json.loads(
                    line.removeprefix("RESULT_JSON:")
                )
                return data
        raise HTTPException(
            status_code=500,
            detail="C++ solver did not return a valid result"
        )
    except subprocess.TimeoutExpired:
        raise HTTPException(
            status_code=408,
            detail="Solver took too long"
        )
    except (OSError, json.JSONDecodeError) as error:
        raise HTTPException(
            status_code=500,
            detail=str(error)
        )


