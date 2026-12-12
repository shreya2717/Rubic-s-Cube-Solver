FROM python:3.14-slim
WORKDIR /app
RUN apt-get update && apt-get install -y g++ \
    && rm -rf /var/lib/apt/lists/*
COPY backend/requirements.txt ./backend/requirements.txt
RUN pip install --no-cache-dir -r backend/requirements.txt
COPY . .
RUN g++ -std=c++20 -O2 \
    RubicsCubeSolver-main/api_main.cpp \
    RubicsCubeSolver-main/Modal/GenericRubiksCube.cpp \
    -o RubicsCubeSolver-main/cube_api
WORKDIR /app/backend
EXPOSE 10000
CMD ["sh", "-c", "uvicorn app:app --host 0.0.0.0 --port ${PORT:-10000}"]
