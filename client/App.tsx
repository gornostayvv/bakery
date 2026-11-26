import type { Product } from './types';
import ProductCard from './components/ProductCard';
import './App.css';

const products: Product[] = [
  {
    id: 1,
    name: 'Круассан',
    price: 4.50,
    quantity: 12,
    selfLifeDays: 2
  },
  {
    id: 2,
    name: 'Батон',
    price: 2.50,
    quantity: 20,
    selfLifeDays: 3
  },
  {
    id: 3,
    name: 'Булочка с корицей',
    price: 3.50,
    quantity: 8,
    selfLifeDays: 2
  },
  {
    id: 4,
    name: 'Пирог с яблоком',
    price: 6.00,
    quantity: 5,
    selfLifeDays: 2
  },
  {
    id: 5,
    name: 'Багет',
    price: 3.00,
    quantity: 15,
    selfLifeDays: 3
  }
];

function App() {
  return (
      <main>
        <h1>Наша пекарня</h1>

        <div className="products">
          {products.map((product) => (
              <ProductCard key={product.id} product={product} />
          ))}
        </div>
      </main>
  );
}

export default App;