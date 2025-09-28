inline std::array<float,2> disp(const Vector& v) {
    return { v.head[0]-v.tail[0], v.head[1]-v.tail[1] };
}

inline float dot2(const std::array<float,2>& u, const std::array<float,2>& v) {
    return u[0]*v[0] + u[1]*v[1];
}

inline float len2(const std::array<float,2>& u) { return dot2(u,u); }

Vector vector_addition(Vector a, Vector b){


    std::array<float,2> da, db;
    da = disp(a);
    db = disp(b);

    Vector out;

    out.tail[0] = a.tail[0];
    out.tail[1] = a.tail[1];

    out.head[0] = out.tail[0] + da[0] + db[0];
    out.head[1] = out.tail[1] + da[1] + db[1];

    return out;
}


Vector projection_of_vector_on_vector(Vector a, Vector b){
    
    constexpr float EPS = 1e-12f;
    auto da = disp(a);
    auto db = disp(b);
    float db2 = len2(db);
    Vector out{};

    out.tail = {0.0f, 0.0f};

    if (db2 < EPS) {
        // b has ~zero length → return a zero vector at anchor
        out.head = out.tail;
        return out;
    }

    // scalar along b’s direction
    float t = dot2(da, db) / db2;           // can be any real (line projection)


    // projected displacement = t * db
    std::array<float,2> proj = { t*db[0], t*db[1] };

    out.head = { out.tail[0] + proj[0], out.tail[1] + proj[1] };
    return out;

}